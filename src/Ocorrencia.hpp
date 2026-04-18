/* Sistema que automatiza o processo de avaliação de docentes credenciados ao Programa de Pós Graduação da Engenharia Elétrica (PPGEE);
 * Autor: Gabriel de Resende Oliveira Marques;
 * Prof.: Bruno Légora;
 * Programação Orientada a Objetos (POO);
 */

#ifndef OCORRENCIA_HPP
#define OCORRENCIA_HPP
#include <string>
#include "Data.hpp"

class Ocorrencia {
private:
    std::string tipo; // "Coordenador" ou "Licenca Maternidade"
    Data inicio;    //Datas que delimitam o período da ocorrência
    Data fim;

public:
    Ocorrencia(const std::string& tipo, const Data& inicio, const Data& fim);

    std::string getTipo() const;    //Método para acessar o tipo
    bool estaAtivoEm(const Data& data) const;   //Método para verificar se a ocorrência estava ativa em certa data
    bool ocorreuNoAnoAnterior(const Data& data) const;  //Método para verificar se a ocorrência aconteceu no ano anterior à data de referência
};
#endif