function Produto(nome, preco){
    if(this.constructor === Produto){
       //Lançando um erro
       throw new Error("Não se pode instanciar uma classe abstrata!");
    }

    this.nome = nome;
    this.preco = preco;
    
}

Produto.prototype.calcularDesconto = function(percentualDesconto){
    throw new Error("O método calcularDesconto() deve ser implementado pelas subclasses");
}


//Subclasse Produto físico
function ProdutoFisico(precoInicial){
    Produto.call(this, "Produto Físico");
    this.preco = precoInicial;
}

ProdutoFisico.prototype = Object.create(Produto.prototype);
ProdutoFisico.prototype.constructor = ProdutoFisico;

ProdutoFisico.prototype.calcularDesconto = function(percentualDesconto){
    const desconto = (this.preco * percentualDesconto) / 100;
    return this.preco - desconto;
}

//Subclasse produto de digital
function ProdutoDigital(precoInicial){
    Produto.call(this, "Produto Digital");
    this.precoInicial = precoInicial;
}

ProdutoDigital.prototype = Object.create(Produto.prototype);
ProdutoDigital.prototype.constructor = ProdutoDigital;

ProdutoDigital.prototype.calcularDesconto = function(percentualDesconto){
    const desconto = (this.precoInicial * percentualDesconto) / 100;
    return this.precoInicial - desconto;
}
const meuProdutoFisico = new ProdutoFisico(100);
console.log("Preço com desconto do produto físico:", meuProdutoFisico.calcularDesconto(10));

const meuProdutoDigital = new ProdutoDigital(80);
console.log("Preço com desconto do produto digital:", meuProdutoDigital.calcularDesconto(15));  