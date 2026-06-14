class SistemaDEReservaDeVoos {
  #listaDeVoos;
  #listaDeReservasFeitas;

  constructor(listaVoos, listaReservas) {
    this.#listaDeVoos = listaVoos;
    this.#listaDeReservasFeitas = listaReservas;  // corrigido aqui
  }

  // Método para obter voos disponíveis (renomear para get)
  getVoosDisponiveis() {
    return this.#listaDeVoos;
  }

  reservaDeAssento() {
    // implementar função
  }

  cancelarReserva() {
    // implementar função
  }

  setReservasDePassageiro() {
    // implementar função
  }
}

const sistemaGerador = () =>{
    return class SIGeradorID{
        #timestampID;
        #serialID;

        constructor(time, serie){
            this.#timestampID = time;
            this.#serialID = serie;
        }

        getID(){
            return `${this.#timestampID}-${this.#serialID}`;
        }

        setNewID(novoID) {
            this.#serialID = novoID;
        }
    }
}