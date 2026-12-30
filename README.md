# WORLD LIFE — Projeto expandido (base de desenvolvimento)

Este ZIP amplia a base inicial com módulos C++ de gameplay e um backend de protótipo em Python/FastAPI.

**Transparência:** isto NÃO é um jogo completo pronto para publicar. Um mundo com 20 países/200 cidades, modelos 3D, animações, multiplayer de produção, anti-cheat robusto e serviços hospedados exige conteúdo, testes, infraestrutura, contas/credenciais e trabalho incremental. Este pacote implementa bases funcionais e contratos iniciais para esses sistemas; não finge que os recursos ausentes já existem.

## Conteúdo
- Unreal Engine 5 C++: personagem replicado, GameMode com limite configurável por instância, PlayerState com carteira, inventário, profissão e identidade básica.
- Backend de protótipo: FastAPI, SQLite, cadastro/login com hash Argon2, JWT, nome único case-insensitive, lista de sessões e reserva de vaga com limite de 50.
- Documentação de arquitetura, países/cidades planejados, profissões, veículos, segurança e etapas.
- Catálogo de dados de países/cidades em JSON para alimentar ferramentas futuras (não são mapas 3D).

## 1. Criar projeto Unreal
No Epic Games Launcher/Unreal Editor:
1. Games > Third Person > C++.
2. Nome do projeto: `WorldLife`.
3. Feche o editor.
4. Copie a pasta `Source/WorldLife` deste pacote para a pasta `Source` do projeto.
5. Se seu projeto já criou um módulo com nome diferente, NÃO substitua diretamente: ajuste o nome do módulo/API macro ou crie o projeto com nome `WorldLife`.
6. Mescle `Config/DefaultInput.ini` e `Config/DefaultGame.ini` com os arquivos existentes.
7. Gere os arquivos de projeto/compile pelo Unreal Editor ou IDE no computador Windows.

O pacote não inclui `.uproject` porque o Unreal Editor precisa gerar os arquivos específicos da versão instalada e plataforma.

## 2. Executar o backend local de protótipo
Requer Python 3.11+.
```bash
cd Backend
python -m venv .venv
# Windows:
.venv\Scripts\activate
# Linux/macOS:
source .venv/bin/activate
pip install -r requirements.txt
uvicorn app.main:app --host 127.0.0.1 --port 8000
```
Documentação da API: http://127.0.0.1:8000/docs

Para testes locais, copie `.env.example` para `.env` e troque `JWT_SECRET` por um segredo aleatório forte.
SQLite é apenas para protótipo. Produção requer PostgreSQL gerenciado, HTTPS, backups, rate limit, monitoramento e gestão segura de segredos.

## 3. Rotas da API
- `POST /auth/register` — cria conta e reserva nome único.
- `POST /auth/login` — autentica e retorna JWT.
- `GET /players/me` — perfil autenticado.
- `GET /servers` — lista sessões registradas.
- `POST /servers` — cria sessão (uso administrativo/protótipo).
- `POST /servers/{server_id}/join` — reserva vaga atomicamente, até 50 por sessão.
- `POST /servers/{server_id}/leave` — libera vaga.

O endpoint de criação de sessão está aberto somente para simplificar testes locais. NÃO exponha essa API publicamente sem autenticação administrativa, validação, rate limits e controles operacionais.

## 4. Limitações que continuam
- Não há integração Unreal ↔ backend pronta: é necessário implementar o cliente HTTP e validar tokens no servidor dedicado.
- Não há servidor Unreal dedicado hospedado, matchmaking global real ou escalonamento automático.
- 50 jogadores é o limite lógico da sessão, não garantia de desempenho.
- Os 200 registros de cidades são dados de planejamento, não cenários 3D.
- Não existem modelos 3D, rigging, animações, áudio, UI final, mapas, missões ou veículos prontos.
- Anti-cheat aqui é uma lista de práticas e arquitetura server-authoritative; não é um produto anti-cheat.
