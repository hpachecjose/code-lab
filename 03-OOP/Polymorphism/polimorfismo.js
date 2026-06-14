// Classe base representa um Animal genérico
class Animal {
  constructor(nome) {
    this.nome = nome;
  }

  // Método que será sobrescrito nas subclasses
  fazerSom() {
    console.log("O animal faz um som genérico.");
  }
}

// Classe Cachorro que sobrescreve o método fazerSom
class Cachorro extends Animal {
  fazerSom() {
    console.log("O cachorro late.");
  }
}

// Classe Gato que também sobrescreve o método fazerSom
class Gato extends Animal {
  fazerSom() {
    console.log("O gato mia.");
  }
}

// Função que aceita qualquer tipo de Animal
function emitirSom(animal) {
  // Aqui ocorre o polimorfismo: cada objeto responde de acordo com sua classe
  animal.fazerSom();
}

// Criando instâncias de diferentes animais
const animais = [
  new Animal("Genérico"),
  new Cachorro("Rex"),
  new Gato("Whiskers")
];

// Percorrendo o array e emitindo sons usando polimorfismo
animais.forEach(emitirSom);
// Saídas:
// O animal faz um som genérico.
// O cachorro late.
// O gato mia.
