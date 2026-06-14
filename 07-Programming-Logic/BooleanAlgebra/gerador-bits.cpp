#include <iostream>
#include <cstdlib>  // Para rand() e srand()
#include <ctime>    // Para time()
#include <iomanip>  // Para std::setprecision

// Função para gerar valor real entre 0 e 5
double gerarValorReal() {
    return static_cast<double>(rand()) / RAND_MAX * 5.0;
}

// Função para gerar bits com base no valor da tensão
int geraBits(double valorTensao) {
    if (valorTensao >= 0 && valorTensao <= 0.8) {
        return 0;
    } else if (valorTensao > 0.8 && valorTensao <= 5.0) {
        return 1;
    }
    return -1; // Caso de erro (não deveria ocorrer)
}

int main() {
    srand(static_cast<unsigned int>(time(0))); // Inicializa gerador de números aleatórios

    double valorTensao = gerarValorReal();
    int bit = geraBits(valorTensao);

    std::cout << "Valor da tensão: " << std::fixed << std::setprecision(2) 
              << valorTensao << " V" << std::endl;
    std::cout << "Bit gerado: " << bit << std::endl;

    return 0;
}
