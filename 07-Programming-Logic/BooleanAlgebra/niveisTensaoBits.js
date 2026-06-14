//Gerador de valores reais entre 0 e 5
function gerarValorReal() {
    return Math.random() * 5;
}

const valorTensao = gerarValorReal();


//Gera os bits com base no valor da tensão

function geraBits(valorTensao){
    if(valorTensao >=0 && valorTensao <= 0.8){
        return 0;
    }else
        if(valorTensao > 0.8 && valorTensao <= 5.0){
            return 1;
        }
}


const bit = geraBits(valorTensao);

console.log(`Valor da tensão: ${valorTensao.toFixed(2)} V`);
console.log(`Bit gerado: ${bit}`);