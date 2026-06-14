/*****************************************************
 * @file      Cadastro.cpp
 * @author    Henrique Pacheco José
 * @data      2026-06-07
 * @brief     Implementação da classe Cadastro e funções de validação de CPF
 * 
 * @description
 *   Este arquivo contém as implementações dos métodos/funções declarados em Cadastro.h.
 *   Inclui: lógica de validação, includes adicionais e código privado.
 * 
 * @objective
 *   Implementar como funciona; compilado separadamente para gerar objeto (.o).
 * 
 * @algoritmo_validacao_cpf
 *   1. Remove pontuação do CPF (apenas mantém dígitos)
 *   2. Verifica se tem 11 dígitos
 *   3. Rejeita sequências com todos dígitos iguais (ex: 000.000.000-00)
 *   4. Calcula primeiro dígito verificador (pesos 10→2)
 *   5. Calcula segundo dígito verificador (pesos 11→2)
 *   6. Compara com os dígitos do CPF original
 * 
 * @copyright 2026 - Todos os direitos reservados.
 * *****************************************************/

#include "Cadastro.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <vector>

// Usar namespace std para simplificar código interno (não recomendado em headers)
using namespace std;

/*============================ CONSTRUÇÃO E MÉTODOS ============================*/

/**
 * @brief Construtor: inicializa o nome do cadastrado.
 * 
 * @param n Nome da pessoa
 */
Cadastro::Cadastro(const std::string& n) : nome(n) {}

/**
 * @brief Imprime o nome do cadastrado.
 */
void Cadastro::imprimir() const {
    std::cout << "Nome: " << nome << '\n';
}

/**
 * @brief Remove pontuação do CPF, retornando apenas dígitos.
 * 
 * @param s CPF com ou sem pontuação
 * @return std::string CPF com apenas 11 dígitos numéricos
 */
std::string Cadastro::gerar_cpf(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    
    // Itera sobre cada caractere e mantém apenas dígitos
    for (char c : s) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            out.push_back(c);
        }
    }
    return out;
}

/*============================ VALIDAÇÃO DE CPF ============================*/

/**
 * @brief Calcula o dígito verificador de um CPF.
 * 
 * @details Algoritmo:
 *   - Multiplica cada número pelo peso correspondente
 *   - Soma todos os resultados
 *   - Resto da divisão por 11
 *   - Se resto < 2 → dígito = 0; se resto ≥ 2 → dígito = 11 - resto
 * 
 * @param numeros Vetor de números (dígitos do CPF)
 * @param pesoInicial Peso inicial para multiplicação (10 para primeiro dígito, 11 para segundo)
 * @return int Dígito verificador (0-9)
 */
int calcDigitoVerificador(const std::vector<int>& numeros, int pesoInicial) {
    int soma = 0;
    int peso = pesoInicial;
    
    for (int n : numeros) {
        soma += n * peso;
        --peso;
    }
    
    int resto = soma % 11;
    return (resto < 2) ? 0 : 11 - resto;
}

/**
 * @brief Função principal de validação de CPF.
 * 
 * @param serie_cpf CPF a validar (com ou sem pontuação)
 * @return true CPF válido
 * @return false CPF inválido
 */
bool valida_cpf(const std::string& serie_cpf) {
    // 1. Remove pontuação (apenas dígitos)
    std::string cpf;
    cpf.reserve(serie_cpf.size());
    for (char c : serie_cpf) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            cpf.push_back(c);
        }
    }
    
    // 2. Verifica se tem exatamente 11 dígitos
    if (cpf.size() != 11) {
        return false;
    }
    
    // 3. Rejeita sequências com todos dígitos iguais
    bool todos_iguais = true;
    for (size_t i = 1; i < cpf.size(); ++i) {
        if (cpf[i] != cpf[0]) {
            todos_iguais = false;
            break;
        }
    }
    if (todos_iguais) {
        return false;
    }
    
    // 4. Converte CPF para vetor de inteiros
    std::vector<int> nums(11);
    for (int i = 0; i < 11; ++i) {
        nums[i] = cpf[i] - '0';
    }
    
    // 5. Calcula primeiro dígito verificador (posição 9)
    //    Usa os 9 primeiros dígitos com pesos 10→2
    std::vector<int> primeiros9(nums.begin(), nums.begin() + 9);
    int d1 = calcDigitoVerificador(primeiros9, 10);
    if (d1 != nums[9]) {
        return false;
    }
    
    // 6. Calcula segundo dígito verificador (posição 10)
    //    Usa os 10 primeiros dígitos com pesos 11→2
    std::vector<int> primeiros10(nums.begin(), nums.begin() + 10);
    int d2 = calcDigitoVerificador(primeiros10, 11);
    if (d2 != nums[10]) {
        return false;
    }
    
    // CPF válido
    return true;
}

/**
 * @brief Função de validação (wrapper para valida_cpf).
 * 
 * @param cpf CPF a validar
 * @return true CPF válido
 * @return false CPF inválido
 */
bool validador_cpf(const std::string& cpf) {
    return valida_cpf(cpf);
}

/*============================ FUNÇÃO MAIN ============================*/

/**
 * @brief Função principal: coleta input do usuário via terminal e valida CPF.
 * 
 * @details Sistema de coleta de input:
 *   1. Exibe mensagem de instrução
 *   2. Lê linha inteira do terminal (getline)
 *   3. Valida CPF usando valida_cpf()
 *   4. Exibe resultado (válido/inválido)
 * 
 * @return int 0 (sucesso)
 */
int main() {
    std::string entrada;
    
    // Exibe mensagem de instrução ao usuário
    std::cout << "Ôh Vascaíno! Digite um CPF (com ou sem pontuação): ";
    std::cout << "(exemplo: 123.456.789-00)\n";
    
    // Coleta input do usuário via terminal (getline lê linha inteira)
    if (!std::getline(std::cin, entrada)) {
        std::cout << "Erro na leitura do input.\n";
        return 0;
    }
    
    // Valida o CPF e exibe resultado
    if (valida_cpf(entrada)) {
        std::cout << "CPF válido.\n";
    } else {
        std::cout << "CPF inválido.\n";
    }
    
    return 0;
}