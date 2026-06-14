const bcrypt = require('bcrypt');

const saltRounds = 10;
const plainPassword = 'minhaSenhaSegura';

async function hashPassword(password) {
  try {
    const hash = await bcrypt.hash(password, saltRounds);
    console.log('Hash gerado:', hash);
    return hash;
  } catch (err) {
    console.error('Erro ao gerar hash:', err);
  }
}

async function verifyPassword(password, hash) {
  try {
    const isMatch = await bcrypt.compare(password, hash);
    console.log(isMatch ? 'Senha válida!' : 'Senha inválida!');
  } catch (err) {
    console.error('Erro ao verificar senha:', err);
  }
}

// Exemplo de uso
(async () => {
  const hash = await hashPassword(plainPassword);
  await verifyPassword(plainPassword, hash);
})();
