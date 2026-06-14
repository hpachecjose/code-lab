class DadosGerais {
    #gerador;
    constructor(geradorEventos) {
        this.#gerador = geradorEventos;
    }

    getGerador() {
        return this.#gerador;
    }

    setNewGerador(newGerador) {
        this.#gerador = newGerador;
    }

    #metodoPrivado() {
        return "Este é um método privado";
    }

    // Novo método público que acessa o método privado
    acessarPrivado() {
        return this.#metodoPrivado();
    }
}

var dadosEventos = new DadosGerais("Sistema de Eventos v1.0");
console.log(dadosEventos.getGerador());
dadosEventos.setNewGerador("Sistema de Eventos v2.0");
console.log(dadosEventos.getGerador());

// Solução: acessar via método público
console.log(dadosEventos.acessarPrivado()); // Funcionará corretamente!
