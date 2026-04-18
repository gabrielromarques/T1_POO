/* Sistema que automatiza o processo de avaliação de docentes credenciados ao Programa de Pós Graduação da Engenharia Elétrica (PPGEE);
 * Autor: Gabriel de Resende Oliveira Marques;
 * Prof.: Bruno Légora;
 * Programação Orientada a Objetos (POO);
 */

#include "Ocorrencia.hpp"

//Simples inicialização com os valores passados
Ocorrencia::Ocorrencia(const std::string& tipo, const Data& inicio, const Data& fim)
    : tipo(tipo), inicio(inicio), fim(fim) {}

std::string Ocorrencia::getTipo() const {
    return tipo;
}

//Verifica se a ocorrência estava ativa na data informada
bool Ocorrencia::estaAtivoEm(const Data& data) const {
    return data >= inicio && data <= fim;
}

//Função que verifica se alguma parte da ocorrência aconteceu no ano anterior à data de referência:
    //Constrói o intervalo 01/01/(ano-1) até 31/12/(ano-1)
    //Verifica se há interseção entre esse intervalo e o da ocorrência
bool Ocorrencia::ocorreuNoAnoAnterior(const Data& data) const {
    Data inicioAnoAnterior("01/01/" + std::to_string(data.getAno() - 1));
    Data fimAnoAnterior("31/12/" + std::to_string(data.getAno() - 1));
    return inicio <= fimAnoAnterior && fim >= inicioAnoAnterior;
}
