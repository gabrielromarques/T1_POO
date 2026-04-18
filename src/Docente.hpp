#ifndef DOCENTE_HPP
#define DOCENTE_HPP
#include <string>
#include <vector>
#include "Data.hpp"
#include "Ocorrencia.hpp"
#include "Publicacao.hpp"

class Docente {
private:
    std::string codigo; //Código identificador do docente
    std::string nome;   //Nome completo do docente
    Data nascimento;    //Data de nascimento do docente
    Data ingresso;  //Data de ingresso no programa
    std::vector<Ocorrencia> ocorrencias;    //Vetor de ocorrências (licenças, coordenação...)
    std::vector<Publicacao*> publicacoes;   //Vetor de ponteiros para objetos Publicacao

public:
    //Inicializa todos os atributos básicos do docente
    Docente(const std::string& codigo, const std::string& nome,
            const Data& nascimento, const Data& ingresso);
    
    //Getters que permitem acessar código e nome fora da classe
    std::string getCodigo() const;
    std::string getNome() const;

    //Métodos para associar mais ocorrências e publicações a este docente
    void adicionarOcorrencia(const Ocorrencia& ocorrencia);
    void adicionarPublicacao(Publicacao* publicacao);
    
    //Cálculo e análise
    double calcularPontuacao(int anoConsulta) const;    //Soma dos pontos de publicações recentes
    std::string motivoRecredenciamento(int anoConsulta) const;  //Retorna o motivo do docente ser, ou não, recredenciado
};
#endif