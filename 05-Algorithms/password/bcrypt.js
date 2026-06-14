//Algoritmo bcrypt/bcrypt.js


//Uma função simples para representar o conceito de 
//funcionamento do algoritmo bcrypt.

function bcrypt(senha, salto, custo){
    //Aplica o algoritmo Blowfish repetidamente, conforme o fator de custo
    for(let i = 0; i < custo; i++){
        senha = Blowfish.encrypt(senha, salto);
    }
    return senha;
}

//Exemplo de uso
const senha = "minha_senha_secreta";
const salto = "salto_aleatorio";
const custo = 12;

const senha_criptografada = bcrypt(senha, salto, custo);
console.log(senha_criptografada);
// Exemplo de uso

