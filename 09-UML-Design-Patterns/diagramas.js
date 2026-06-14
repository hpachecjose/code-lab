class UmaClasse{
    _nome;
    #idade;
    constructor(nome, idade, sobrenome){
        this._nome = nome;
        this.#idade = idade;
        this.sobrenome = sobrenome;
    }
    get nome(){
        return this._nome;
    }
    set nome(novoNome){
        this._nome = novoNome;
    }
    get idade(){
        return this.#idade;
    }
    set idade(novaIdade){
        this.#idade = novaIdade;
    }
    get sobrenome(){
        return this.sobrenome;
    }
    set sobrenome(novoSobrenome){
        this.sobrenome = novoSobrenome;
    }
}







