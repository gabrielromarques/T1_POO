/* Sistema que automatiza o processo de avaliação de docentes credenciados ao Programa de Pós Graduação da Engenharia Elétrica (PPGEE);
 * Autor: Gabriel de Resende Oliveira Marques;
 * Prof.: Bruno Légora;
 * Programação Orientada a Objetos (POO);
 */

#ifndef PUBLICACAO_HPP
#define PUBLICACAO_HPP
#include <string>
#include <vector>

class Publicacao {
private:
    int ano;    //Ano de publicação
    std::string nomeVeiculo;    //Nome do periódico ou conferência
    std::string titulo;     //Título da publicação
    std::vector<std::string> autores;   //Lista de nomes dos autores
    double fatorImpacto;    //Nota de impacto da publicação
    bool isPeriodico; // true = periódico, false = conferência

public:
    Publicacao(int ano, const std::string& nome, const std::string& titulo,
               const std::vector<std::string>& autores, double fator, bool isPeriodico);

    int getAno() const;
    double getPontuacao() const;    //Método que retorna a pontuação da publicação, de acordo com o tipo
    std::string getTipo() const;    //Método que retorna "Periodico" ou "Conferencia"
    std::string getNomeVeiculo() const;
    std::string getTitulo() const;
    std::vector<std::string> getAutores() const;
    double getFatorImpacto() const;
};
#endif