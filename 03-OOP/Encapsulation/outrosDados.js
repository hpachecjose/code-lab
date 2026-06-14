class Dados{
    //Protected
    _nome;
    _idade;
    _situacao;

    //Private
    #serie;
    #id;

    //Public
    constructor(nome, idade, situacao, serie, id){
        this._nome = nome;
        this._idade = idade;
        this._situacao = situacao;
        this.#serie = serie;
        this.#id = id;
    }
    getNome(){
        return this._nome;
    }
    getIdade(){
        return this._idade;
    }
    getSituacao(){
        return this._situacao;
    }
    


}