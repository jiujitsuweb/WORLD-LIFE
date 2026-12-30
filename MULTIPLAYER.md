# Multiplayer e matchmaking

Meta: 50 jogadores por instância. 200 jogadores simultâneos é uma hipótese inicial de capacidade agregada (por exemplo, quatro instâncias cheias), não garantia.

Para produção:
- Unreal Dedicated Server em hospedagem compatível.
- Matchmaker cria/seleciona sessão e reserva vaga.
- Servidor de jogo confirma presença por heartbeat.
- Autenticação de sessão e proteção contra replay.
- Presença real substitui contadores incrementados manualmente.
- PostgreSQL com transações atômicas; Redis pode ajudar em presença/fila.
- Monitoramento de CPU, memória, banda, tick rate, packet loss e latência.
