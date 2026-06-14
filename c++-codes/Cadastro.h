/*****************************************************
 * @file      Cadastro.h
 * @author    Henrique Pacheco José
 * @data      2026-06-07
 * @brief     Cabeçalho de classes para cadastro e validação de CPF
 * 
 * @description
 *   Este arquivo contém as declarações públicas (interfaces) da API de cadastro.
 *   Inclui: declarações de classes, structs, assinaturas de funções, constantes,
 *   typedefs, templates e includes necessários para usar a API.
 * 
 * @objective
 *   Expor o que existe e como usar; sem (ou com pouca) implementação.
 *   Geralmente protegido por include guards ou #pragma once.
 * 
 * @copyright 2026 - Todos os direitos reservados.
 * *****************************************************/

#pragma once
#include <string>

// Constante: nº máximo de dígitos de um CPF (11 dígitos numéricos)
#define MAX_DIG_CPF 11

/**
 * @brief Valida um CPF retornando seu status como booleano.
 * 
 * @note Esta função foi reescrita para retornar bool (não T).
 *       O template original estava mal definido e não completava a lógica.
 * 
 * @param serie_cpf CPF como string (pode conter pontuação: ###.###.###-##)
 * @return true Se o CPF é válido (matemáticamente e formatamente)
 * @return false Se o CPF é inválido
 */
bool valida_cpf(const std::string& serie_cpf);

/**
 * @brief Função de validação (exemplo de estrutura correta).
 * 
 * @note Esta função foi corrigida: o if() original estava sem condição.
 *       Agora delega para valida_cpf() que implementa a lógica completa.
 * 
 * @param cpf CPF a ser validado
 * @return true Se válido
 * @return false Se inválido
 */
bool validador_cpf(const std::string& cpf);

/**
 * @brief Classe para gerência de cadastro de pessoas.
 * 
 * @details Contém:
 *   - Nome do cadastrado
 *   - Geração de CPF (remoção de pontuação)
 *   - Impressão de dados
 */
class Cadastro {
public:
    /**
     * @brief Construtor da classe Cadastro.
     * 
     * @param nome Nome da pessoa a ser cadastrada
     */
    Cadastro(const std::string& nome);

    /**
     * @brief Imprime os dados do cadastrado no terminal.
     * 
     * @details Formato: "Nome: <nome>"
     */
    void imprimir() const;

    /**
     * @brief Gera um CPF limpo (apenas dígitos) do CPF fornecido.
     * 
     * @param cpf_com_pontuação CPF com ou sem pontuação (ex: "123.456.789-00")
     * @return std::string CPF com apenas dígitos (ex: "12345678900")
     */
    std::string gerar_cpf(const std::string& cpf_com_pontuação);

private:
    std::string nome;  // Nome do cadastrado
};z