import bcrypt

# Gerar um hash para a senha
senha = b"minha_senha_secreta"
salt = bcrypt.gensalt()
hash_senha = bcrypt.hashpw(senha, salt)

# Verificar a senha
senha_correta = bcrypt.checkpw(senha, hash_senha)
print("Senha correta:", senha_correta)
