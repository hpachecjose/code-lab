const readline = require("readline");

// Cria interface para entrada de dados
const rl = readline.createInterface({
  input: process.stdin,
  output: process.stdout
});

// Pergunta ao usuário
rl.question('Digite uma lista de números separados por espaço: ', (input) => {
  const nums = input.split(' ').map(Number);
  sequenceAnalysis(nums); // análise básica
  const result = wiggleMaxLength(nums); // desafio principal

  console.log(`Comprimento da sequência alternante máxima: ${result}`);
  rl.close();
});

// Função principal do desafio
function wiggleMaxLength(nums) {
  if (nums.length === 0) return 0;

  let up = 1;
  let down = 1;

  for (let i = 1; i < nums.length; i++) {
    if (nums[i] > nums[i - 1]) up = down + 1;
    else if (nums[i] < nums[i - 1]) down = up + 1;
  }

  return Math.max(up, down);
}

/*
 * Função auxiliar: faz análises básicas da sequência
 */
function sequenceAnalysis(sequence) {
  if (!Array.isArray(sequence)) {
    console.log("Erro: a entrada não é um array.");
    return;
  }

  if (!sequence.every(num => typeof num === "number" && !isNaN(num))) {
    console.log("Erro: todos os valores devem ser numéricos.");
    return;
  }

  console.log(`Tamanho da sequência: ${sequence.length}`);

  const crescente = sequence.every((v, i, arr) => i === 0 || arr[i] > arr[i - 1]);
  const decrescente = sequence.every((v, i, arr) => i === 0 || arr[i] < arr[i - 1]);

  if (crescente) console.log("A sequência é estritamente crescente.");
  else if (decrescente) console.log("A sequência é estritamente decrescente.");
  else console.log("A sequência é mista (alternante ou irregular).");
}
