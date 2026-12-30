# Status honesto da implementação

## Implementado nesta base
- [x] Estrutura inicial de módulo Unreal C++.
- [x] Personagem replicado com movimento básico.
- [x] PlayerState replicado com carteira, profissão e experiência.
- [x] Inventário básico validado no servidor.
- [x] Catálogo inicial de algumas profissões.
- [x] Backend de protótipo com cadastro, login, hash Argon2, JWT e unicidade de username.
- [x] API de listagem/criação de sessões e reserva de vagas com limite configurável até 50.
- [x] Catálogo de países/cidades como dados de planejamento.

## Ainda precisa de desenvolvimento e validação
- [ ] Cliente Unreal integrado ao backend e validação do token pelo servidor de jogo.
- [ ] PostgreSQL em ambiente hospedado, migrações, backups e observabilidade.
- [ ] Matchmaking de produção, provisionamento de servidores dedicados, heartbeat e limpeza de reservas expiradas.
- [ ] Autorização administrativa para criar/encerrar sessões.
- [ ] Rate limiting, verificação de e-mail, recuperação de senha, MFA e proteção contra abuso.
- [ ] Anti-cheat de produção e validações server-authoritative para todas as ações.
- [ ] Modelos 3D, personagens, skins, roupas, veículos, animações, sons e UI.
- [ ] Construção dos mapas e interiores das cidades.
- [ ] IA de NPCs, trânsito, clima, economia completa, telefone, empresas e construção.
- [ ] Testes funcionais, rede, segurança, desempenho e carga para 50 jogadores.

## Aviso
Uma contagem `current_players` na API não representa jogadores conectados de verdade a um servidor Unreal. Produção precisa de integração com o processo de servidor dedicado, heartbeat, autenticação de sessão e atualização confiável de presença.
