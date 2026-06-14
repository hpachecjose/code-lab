class EntidadeRandomica{
    constructor(idRand, valorRand){
        this.idRand = idRand;
        this.valorRand = valorRand;
    }

    getIdRand(){
        return this.idRand;
    }

    getValorRand(){
        return this.valorRand;
    }
}


var entidades = [];

function criarEntidadesRandomicas(){
    for(let index = 0; index < 10; index++){
        let idRand = Math.floor(Math.random() * 100);
        let valorRand = Math.floor(Math.random() * 1000);
        let entidade = new EntidadeRandomica(idRand, valorRand);
        entidades.push(entidade);
    }

    return entidades;
}

console.lg(criarEntidadesRandomicas());