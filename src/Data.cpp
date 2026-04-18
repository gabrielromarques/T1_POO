/* Sistema que automatiza o processo de avaliação de docentes credenciados ao Programa de Pós Graduação da Engenharia Elétrica (PPGEE);
 * Autor: Gabriel de Resende Oliveira Marques;
 * Prof.: Bruno Légora;
 * Programação Orientada a Objetos (POO);
 */

#include "Data.hpp"
#include <sstream>
#include <iomanip>

Data::Data() : dia(0), mes(0), ano(0) {}    //Inicializa a data como 00/00/0000

//Recebe uma string como "23/04/2021" e extrai os números, ignorando as barras. Usa stringstream para isso
Data::Data(const std::string& dataStr) {
    std::stringstream ss(dataStr);
    char barra;
    ss >> dia >> barra >> mes >> barra >> ano;
}

//A data é menor se o ano for menor, ou se os anos forem iguais e o mês for menor
bool Data::operator<(const Data& outra) const {
    if (ano != outra.ano) return ano < outra.ano;
    if (mes != outra.mes) return mes < outra.mes;
    return dia < outra.dia;
}

//Implementação dos operadores lógicos
bool Data::operator<=(const Data& outra) const {
    return *this < outra || *this == outra;
}

bool Data::operator==(const Data& outra) const {
    return dia == outra.dia && mes == outra.mes && ano == outra.ano;
}

bool Data::operator>=(const Data& outra) const {
    return !(*this < outra);
}

// Calcula a idade da pessoa que nasceu nessa data (this), usando uma data de referência
int Data::idadeEm(const Data& referencia) const {
    int idade = referencia.ano - ano;   
    if (referencia.mes < mes || (referencia.mes == mes && referencia.dia < dia)) {
        idade--;    //Se ainda não fez aniversário no ano da referência, diminui 1 da idade
    }
    return idade;
}

//Verifica se a data está dentro de um intervalo (inclusive nos extremos)
bool Data::entre(const Data& inicio, const Data& fim) const {
    return (*this >= inicio && *this <= fim);
}

//Retorna apenas o ano, útil para filtros e contagens
int Data::getAno() const {
    return ano;
}
