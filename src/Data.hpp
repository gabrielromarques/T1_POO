/* Sistema que automatiza o processo de avaliação de docentes credenciados ao Programa de Pós Graduação da Engenharia Elétrica (PPGEE);
 * Autor: Gabriel de Resende Oliveira Marques;
 * Prof.: Bruno Légora;
 * Programação Orientada a Objetos (POO);
 */

#ifndef DATA_HPP
#define DATA_HPP
#include <string>
class Data {
private:
    int dia, mes, ano;

public:
    Data(); //Construtor padrão;
    Data(const std::string& dataStr); // Construtor que recebe uma string no formato "dd/mm/aaaa"

    //Operadores de comparação entre datas
    bool operator<(const Data& outra) const;
    bool operator<=(const Data& outra) const;
    bool operator==(const Data& outra) const;
    bool operator>=(const Data& outra) const;

    int idadeEm(const Data& referencia) const;  //Calcula idade com base numa data de referência
    bool entre(const Data& inicio, const Data& fim) const;  //Verifica se está entre duas datas

    int getAno() const; //Retorna o ano
};
#endif