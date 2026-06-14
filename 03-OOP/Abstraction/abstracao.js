    // Simula uma classe abstrata "Forma"
    function Forma(tipo) {
      if (this.constructor === Forma) {
        throw new Error("Não se pode instanciar uma classe abstrata!");
      }
      this.tipo = tipo;
    }

    // Método "abstrato" que deve ser implementado pelas subclasses
    Forma.prototype.calcularArea = function() {
      throw new Error("O método calcularArea() deve ser implementado pelas subclasses");
    };


        // Subclasse: Círculo
    function Circulo(raio) {
      Forma.call(this, "Círculo"); // Chama o construtor da classe base
      this.raio = raio;
    }
    Circulo.prototype = Object.create(Forma.prototype); // Herança
    Circulo.prototype.constructor = Circulo; // Corrigir o construtor

    Circulo.prototype.calcularArea = function() {
      return Math.PI * this.raio * this.raio;
    };

    // Subclasse: Retângulo
    function Retangulo(largura, altura) {
      Forma.call(this, "Retângulo");
      this.largura = largura;
      this.altura = altura;
    }
    Retangulo.prototype = Object.create(Forma.prototype);
    Retangulo.prototype.constructor = Retangulo;

    Retangulo.prototype.calcularArea = function() {
      return this.largura * this.altura;
    };

        const meuCirculo = new Circulo(5);
    console.log("Área do círculo:", meuCirculo.calcularArea()); // Saída: Área do círculo: 78.5398...

    const meuRetangulo = new Retangulo(4, 6);
    console.log("Área do retângulo:", meuRetangulo.calcularArea()); // Saída: Área do retângulo: 24