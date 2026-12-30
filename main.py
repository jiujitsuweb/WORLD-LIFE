import re
import secrets
from fastapi import FastAPI, Depends, HTTPException, status
from sqlalchemy.orm import Session
from sqlalchemy import func
from .database import Base, engine, get_db
from .models import Player, GameServer
from .schemas import RegisterRequest, LoginRequest, TokenResponse, PlayerResponse, ServerCreate
from .security import hash_password, verify_password, create_access_token
from .deps import current_player

Base.metadata.create_all(bind=engine)
app = FastAPI(title="WORLD LIFE API", version="0.2.0",
              description="Backend de protótipo. Não publicar sem hardening.")

@app.get("/health")
def health():
    return {"status": "ok", "project": "WORLD LIFE"}

@app.post("/auth/register", response_model=TokenResponse, status_code=201)
def register(payload: RegisterRequest, db: Session = Depends(get_db)):
    normalized = payload.username.casefold()
    email = payload.email.casefold()
    if db.query(Player).filter(Player.username_normalized == normalized).first():
        raise HTTPException(status_code=409, detail="Nome já está em uso")
    if db.query(Player).filter(func.lower(Player.email) == email).first():
        raise HTTPException(status_code=409, detail="E-mail já cadastrado")
    player = Player(username=payload.username, username_normalized=normalized,
                    email=email, password_hash=hash_password(payload.password))
    db.add(player)
    try:
        db.commit()
        db.refresh(player)
    except Exception:
        db.rollback()
        raise HTTPException(status_code=409, detail="Nome ou e-mail indisponível")
    return {"access_token": create_access_token(str(player.id))}

@app.post("/auth/login", response_model=TokenResponse)
def login(payload: LoginRequest, db: Session = Depends(get_db)):
    player = db.query(Player).filter(func.lower(Player.email) == payload.email.casefold()).first()
    if not player or not verify_password(payload.password, player.password_hash):
        raise HTTPException(status_code=401, detail="E-mail ou senha incorretos")
    return {"access_token": create_access_token(str(player.id))}

@app.get("/players/me", response_model=PlayerResponse)
def me(player: Player = Depends(current_player)):
    return {"username": player.username, "email": player.email}

@app.get("/servers")
def list_servers(db: Session = Depends(get_db)):
    servers = db.query(GameServer).filter(GameServer.status == "online").all()
    return [{"id": s.id, "region": s.region, "address": s.address,
             "players": s.current_players, "capacity": s.max_players,
             "available": max(0, s.max_players - s.current_players)} for s in servers]

@app.post("/servers", status_code=201)
def create_server(payload: ServerCreate, db: Session = Depends(get_db)):
    # APENAS PARA TESTE LOCAL. Em produção, exigir credencial de serviço/admin.
    if db.query(GameServer).filter(GameServer.id == payload.id).first():
        raise HTTPException(status_code=409, detail="ID de servidor já existe")
    server = GameServer(id=payload.id, region=payload.region, address=payload.address,
                        max_players=payload.max_players, current_players=0)
    db.add(server); db.commit()
    return {"created": True, "id": server.id}

@app.post("/servers/{server_id}/join")
def join_server(server_id: str, player: Player = Depends(current_player),
                db: Session = Depends(get_db)):
    # Lock de linha é dependente do banco. SQLite serve apenas para protótipo local;
    # produção deve usar PostgreSQL e UPDATE condicional/transação atômica.
    server = db.query(GameServer).filter(GameServer.id == server_id).with_for_update().first()
    if not server or server.status != "online":
        raise HTTPException(status_code=404, detail="Servidor indisponível")
    if server.current_players >= server.max_players:
        raise HTTPException(status_code=409, detail="Servidor cheio")
    server.current_players += 1
    db.commit()
    return {"joined": True, "server_id": server.id,
            "players": server.current_players, "capacity": server.max_players}

@app.post("/servers/{server_id}/leave")
def leave_server(server_id: str, player: Player = Depends(current_player),
                 db: Session = Depends(get_db)):
    server = db.query(GameServer).filter(GameServer.id == server_id).with_for_update().first()
    if not server:
        raise HTTPException(status_code=404, detail="Servidor não encontrado")
    server.current_players = max(0, server.current_players - 1)
    db.commit()
    return {"left": True, "players": server.current_players}
