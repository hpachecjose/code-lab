function geradorNumeroCarros() {
    return Math.floor(Math.random() * 100);
}

var numeroCarrosVia = geradorNumeroCarros();

function semaforo(numeroCarrosVia) {

    // Gera estados aleatórios
    const luzVermelha = Math.random() < 0.5 ? 'aceso' : 'apagado';
    const luzAmarela = Math.random() < 0.5 ? 'aceso' : 'apagado';
    const luzVerde = Math.random() < 0.5 ? 'aceso' : 'apagado';

    if (numeroCarrosVia < 50) {
        return 'Semáforo desligado';
    }

    function funcaoSemaforo() {
        if (luzVermelha === 'aceso' && luzAmarela === 'apagado' && luzVerde === 'apagado') {
            return 'Pare';
        } else if (luzVermelha === 'apagado' && luzAmarela === 'aceso' && luzVerde === 'apagado') {
            return 'Atenção';
        } else if (luzVermelha === 'apagado' && luzAmarela === 'apagado' && luzVerde === 'aceso') {
            return 'Siga';
        } else {
            return 'Configuração inválida do semáforo';
        }
    }

    return funcaoSemaforo();
}

console.log(semaforo(numeroCarrosVia));
