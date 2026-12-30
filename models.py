from datetime import datetime
from sqlalchemy import Column, Integer, String, DateTime, ForeignKey, UniqueConstraint
from .database import Base

class Player(Base):
    __tablename__ = "players"
    id = Column(Integer, primary_key=True, index=True)
    username = Column(String(24), nullable=False, unique=True, index=True)
    username_normalized = Column(String(24), nullable=False, unique=True, index=True)
    email = Column(String(254), nullable=False, unique=True, index=True)
    password_hash = Column(String(255), nullable=False)
    created_at = Column(DateTime, default=datetime.utcnow, nullable=False)

class GameServer(Base):
    __tablename__ = "game_servers"
    id = Column(String(40), primary_key=True)
    region = Column(String(40), nullable=False, default="south-america")
    address = Column(String(255), nullable=False)
    max_players = Column(Integer, nullable=False, default=50)
    current_players = Column(Integer, nullable=False, default=0)
    status = Column(String(20), nullable=False, default="online")
