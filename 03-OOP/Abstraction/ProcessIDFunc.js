function ProcessIDFunc(id){
    if(this.constructor === ProcessIDFunc){
    throw new Error("Não se pode instanciar uma classe abstrata!");
    }
    this.id  = id;
}

ProcessIDFunc.prototype.getId = function(){
    return this.id;
}




//Subclasse: Processo de Entrada
function InputProcessFunc(timestamp, local, serie){
    ProcessIDFunc.call(this, "InputProcessFunc");
    this.timestamp =  timestamp;
    this.local = local;
    this.serie = serie;
}

InputProcessFunc.prototype = Object.create(ProcessIDFunc.prototype);
InputProcessFunc.prototype.constructor = InputProcessFunc;

InputProcessFunc.prototype.geraEntrada = function(){
    class Entrada{
        constructor(localEntrada, dataEntrada){
            this.localEntrada = localEntrada;
            this.dataEntrada = dataEntrada;
        }

        getEntrada(){
            return{
                localEntrada: this.localEntrada,
                dataEntrada: this.dataEntrada
            }
        }
    }
}




//Subclasse Processo de saída
function OutputProcessFunc(timestamp, local, serie){
    ProcessIDFunc.call(this, "OutputProcessFunc");
    this.timestamp =  timestamp;
    this.local = local;
    this.serie = serie;
}

OutputProcessFunc.prototype = Object.create(ProcessIDFunc.prototype);
OutputProcessFunc.prototype.constructor = OutputProcessFunc;

OutputProcessFunc.prototype.geraSaida = function(){
    class Saida{
        constructor(localSaida, dataSaida){
            this.localSaida = localSaida;
            this.dataSaida = dataSaida;
        }

        getSaida(){
            return{
                localSaida: this.localSaida,
                dataSaida: this.dataSaida
            }
        }
    }
}