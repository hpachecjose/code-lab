function generateValidCPF(){
    //Gera os 9 primeiros dígitos do  CPF
    const base = Array.from({length:9}, () =>{
        Math.floor (Math.random() * 10);
    });

    //Calcula os dígitos verificadores
    const digit1 = calculateDigit(base, 10);
    const digit2 = calculateDigit([...base, digit], 11);

    return [...base, digit1, digit2].join('');
}