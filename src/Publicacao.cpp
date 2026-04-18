/* Sistema que automatiza o processo de avaliação de docentes credenciados ao Programa de Pós Graduação da Engenharia Elétrica (PPGEE);
 * Autor: Gabriel de Resende Oliveira Marques;
 * Prof.: Bruno Légora;
 * Programação Orientada a Objetos (POO);
 */

#include "Publicacao.hpp"

//Construtor que inicializa todos os atributos da publicação com os valores passados
Publicacao::Publicacao(int ano, const std::string& nome, const std::string& titulo,
                       const std::vector<std::string>& autores, double fator, bool isPeriodico)
    : ano(ano), nomeVeiculo(nome), titulo(titulo), autores(autores), fatorImpacto(fator), isPeriodico(isPeriodico) {}

//Se for um periódico, a pontuação é igual ao fator de impacto
//Se for conferência, a pontuação é metade do fator de impacto
int Publicacao::getAno() const {
    return ano;
}

double Publicacao::getPontuacao() const {
    return isPeriodico ? fatorImpacto : fatorImpacto * 0.5;
}

std::string Publicacao::getTipo() const {
    return isPeriodico ? "Periodico" : "Conferencia";
}

std::string Publicacao::getNomeVeiculo() const {
    return nomeVeiculo;
}

std::string Publicacao::getTitulo() const {
    return titulo;
}

std::vector<std::string> Publicacao::getAutores() const {
    return autores;
}

double Publicacao::getFatorImpacto() const {
    return fatorImpacto;
}