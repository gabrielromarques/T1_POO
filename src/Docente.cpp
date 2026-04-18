/* Sistema que automatiza o processo de avaliação de docentes credenciados ao Programa de Pós Graduação da Engenharia Elétrica (PPGEE);
 * Autor: Gabriel de Resende Oliveira Marques;
 * Prof.: Bruno Légora;
 * Programação Orientada a Objetos (POO);
 */

#include "Docente.hpp"

//Construtor que inicializa os atributos de um docente como código(tipo matrícula), nome, data de nascimento e a data dde ingresso no programa
Docente::Docente(const std::string& codigo, const std::string& nome,
                 const Data& nascimento, const Data& ingresso)
    : codigo(codigo), nome(nome), nascimento(nascimento), ingresso(ingresso) {}

//Métodos de acesso para o código e o nome do docente
std::string Docente::getCodigo() const {
    return codigo;
}

std::string Docente::getNome() const {
    return nome;
}

//Adição de daods (Permitem acumular ocorrências institucionais e publicações)
void Docente::adicionarOcorrencia(const Ocorrencia& ocorrencia) {
    ocorrencias.push_back(ocorrencia);
}

void Docente::adicionarPublicacao(Publicacao* publicacao) {
    publicacoes.push_back(publicacao);
}

//Cálculo da pontuação (soma os pontos das publicações dos dois anos anteriores ao ano de consulta)
double Docente::calcularPontuacao(int anoConsulta) const {
    double total = 0.0;
    for (const auto& pub : publicacoes) {
        int ano = pub->getAno();    //Método para filtro
        if (ano == anoConsulta - 1 || ano == anoConsulta - 2) {
            total += pub->getPontuacao();   //Método para o somatório
        }
    }
    return total;
}

//Verificação de Recredenciamento (método central de decisão)
std::string Docente::motivoRecredenciamento(int anoConsulta) const {
    Data dataConsulta("01/01/" + std::to_string(anoConsulta));
    for (const auto& o : ocorrencias) {
        if (o.getTipo() == "Coordenador" && o.estaAtivoEm(dataConsulta)) return "Coordenador";
        if (o.getTipo() == "Licenca Maternidade") {
            if (o.estaAtivoEm(dataConsulta) || o.ocorreuNoAnoAnterior(dataConsulta)) return "Licenca Maternidade";
        }
    }
    if (ingresso >= Data("01/01/" + std::to_string(anoConsulta - 2))) return "PPJ";
    if (nascimento.idadeEm(dataConsulta) >= 60) return "PPS";
    if (calcularPontuacao(anoConsulta) >= 2.0) return "Sim";
    return "Nao";
}