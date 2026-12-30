# Segurança e anti-cheat — requisitos

- Cliente nunca decide saldo, preço, XP, inventário, dano, propriedade ou resultado de missão.
- Servidor valida distância, cadência, permissões, pré-requisitos, estado e limites de cada ação.
- Não confiar em nome, ID, moeda ou quantidade enviados pelo cliente.
- Usar HTTPS para API e transporte seguro apropriado para jogo.
- Segredos apenas no servidor/secret manager; nunca incluir chave privada em app.
- Limitar tentativas de login, cadastro e operações sensíveis.
- Registrar eventos suspeitos sem banimento automático baseado em um único sinal.
- Aplicar atualizações, backups, logs, alertas e resposta a incidentes.
- Considerar soluções anti-cheat comerciais apenas após definir plataforma, orçamento e modelo de ameaça.
