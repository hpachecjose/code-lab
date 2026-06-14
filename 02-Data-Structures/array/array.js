const readline = require("readline");

//Criando a interface para entrada de dados
const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
});


//Faz a pergunta para o usuário preencher os dados
rl.question('Digite uma lista de números separados por espaço: ', (input) => {
  // Divide o input em array de inteiros
  const nums = input.split(' ').map(Number);

  // Chama a função principal
  const result = wiggleMaxLength(nums);

  console.log(`Comprimento da sequência alternante máxima: ${result}`);

  // Fecha o readline
  rl.close();
});
var sequence = [1, 6, 2, 5, 3, 4];

/*
 *  Esta função faz algumas análises da entrada:
 * - Verifica se é um array
 * - Verifica o tamanho do array
 * - Verifica se a sequência é crescente, decrescente ou mista
 */

function sequenceAnalysis(sequence) {
  result = [];
  //Verifica se é um array
  var iSArray =
    Function.iSArray ||
    function (sequence) {
      return (
        typeof sequence === "object" &&
        Object.prototype.toString.call(sequence) === "[object Array]"
      );
    };
  //Verifica o tamanho do array
  const sequenceLength = (sequence) => {
    return sequence.length;
  };
  //Verifica se toda a sequência é numérica
  const isNumeric = (sequence) => {
    return sequence.every(function (elem) {
      return typeof elem === "number";
    });
  };

  for (let index = 0; index < result.length; index++) {
    result.pop();
  }
}

function main(input) {}
