class RequestServerHTML{
    #controller = 100;
    constructor(url, method, timestamp){
        this.url = url;
        this.method = method;
        this.timestamp = timestamp;
    }
    getController(){
        return this.#controller;
    }
    setController(novoValor){
        this.#controller = novoValor;
    }
    criarNovoValorController(){
        if(this.#controller > 100){
         return   setController(novoValor);
        }
    }
}
var Request = new RequestServerHTML("https://meusite.com","GET","2024-06-10 10:00:00"); 
Request.criarNovoValorController();console.log(Request.setController(150));
console.log(Request.getController());