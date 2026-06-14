class SuperClasse{
    //Atributos secretos
    _valorRandomico = Math.random().toFixed(2);
    //Atributo Privado
    #segredoDaSuperClasse = "Palmeiras não tem mundial";

    //Método publico
    mostrarValorRandomico(){ 
        console.log(this._valorRandomico);
    }

    mostrarSegredoDaSuperClasse(){
        console.log(this.#segredoDaSuperClasse);
    }
}

class SubClasse extends SuperClasse{
    super(atributoSubClasse){
        this.atributoSubClasse = atributoSubClasse;
    }
    mostrarAtributoSubClasse(){
        this.atributoSubClasse = this.mostrarValorRandomico();
        console.log(this.atributoSubClasse) ;
    }
}

const sub = new SubClasse('Valor da subclasse');
sub.mostrarAtributoSubClasse();
sub.mostrarValorRandomico();
sub.mostrarSegredoDaSuperClasse(); //Erro, atributo privado não pode ser acessado fora da classe onde foi declarado  