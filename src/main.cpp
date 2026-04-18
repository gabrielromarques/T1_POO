/* Sistema que automatiza o processo de avaliação de docentes credenciados ao Programa de Pós Graduação da Engenharia Elétrica (PPGEE);
 * Autor: Gabriel de Resende Oliveira Marques;
 * Prof.: Bruno Légora;
 * Programação Orientada a Objetos (POO);
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <filesystem>
#include <iomanip>
#include <algorithm>
#include "Docente.hpp"

using namespace std;

//Tem como objetivo dividir uma string em partes separadas por um caractere delimitador
//Nesse caso, ela vai quebrar as linhas dos arquivos .csv
vector<string> split(const string& str, char delim) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(str);
    while (getline(tokenStream, token, delim)) {
        tokens.push_back(token);
    }
    return tokens;
}

int main() {
    string pasta;
    int anoConsulta;

    //Solicitação da pasta que contém os arquivos de entradae o ano de consulta
    cout << "Digite o nome da pasta com os arquivos de entrada: ";
    cin >> pasta;
    cout << "Digite o ano para consulta: ";
    cin >> anoConsulta;

    map<string, Docente*> docentes;     //Mapa de docentes 
    vector<Publicacao*> todasPublicacoes;   //Vetor com todas as publicações

    // Leitura do arquivo docentes.csv
    ifstream arqDocentes(pasta + "/docentes.csv");
    string linha;
    getline(arqDocentes, linha); // Descarta header
    while (getline(arqDocentes, linha)) {
        auto dados = split(linha, ';');

        //Cria objetos Docente com nome, código, datas de início e fim de atuação
        Docente* d = new Docente(dados[0], dados[1], Data(dados[2]), Data(dados[3]));
        docentes[dados[0]] = d; //Armazena no mapa docentes
    }
    arqDocentes.close();

    // Leitura do arquivo ocorrencias.csv
    ifstream arqOcorrencias(pasta + "/ocorrencias.csv");
    getline(arqOcorrencias, linha);
    while (getline(arqOcorrencias, linha)) {
        auto dados = split(linha, ';');
        Ocorrencia o(dados[1], Data(dados[2]), Data(dados[3])); //Cria objetos Ocorrencia e associa ao docente correspondente via adicionarOcorrencia
        if (docentes.count(dados[0]))
            docentes[dados[0]]->adicionarOcorrencia(o);
    }
    arqOcorrencias.close();

    // Leitura do arquivo publicacoes.csv
    ifstream arqPub(pasta + "/publicacoes.csv");
    getline(arqPub, linha);
    while (getline(arqPub, linha)) {
        auto dados = split(linha, ';');
        int ano = stoi(dados[0]);
        string nome = dados[1];
        string titulo = dados[2];
        vector<string> autores = split(dados[3], ',');
        bool isPeriodico = dados[5] != "";
        std::string impactoStr = dados[9];
        std::replace(impactoStr.begin(), impactoStr.end(), ',', '.');
        double fatorImpacto = stod(impactoStr);

        //Lê os dados de publicações, como ano, título, autores, fator de impacto, tipo
        //Cria objeto Publicacao e associa a cada autor
        Publicacao* p = new Publicacao(ano, nome, titulo, autores, fatorImpacto, isPeriodico);
        todasPublicacoes.push_back(p);
        for (auto& cod : autores) {
            if (docentes.count(cod))
                docentes[cod]->adicionarPublicacao(p);
        }
    }
    arqPub.close();

    // Criação da pasta de saída
    filesystem::create_directory(pasta + "/saida");

    // Geração do relatório 1-recredenciamento.csv
    ofstream out1(pasta + "/saida/1-recredenciamento.csv");
    out1 << "nome;pontuacao;recredenciado?\n";
    for (auto& [cod, d] : docentes) {
        double pont = d->calcularPontuacao(anoConsulta);    //Para cada docente, calcula a pontuação no ano e o motivo de recredenciamento
        string motivo = d->motivoRecredenciamento(anoConsulta);
        out1 << d->getNome() << ";" << fixed << setprecision(3) << pont << ";" << motivo << "\n";
    }
    out1.close();

    // Geração do relatório 2-publicacoes.csv
    ofstream out2(pasta + "/saida/2-publicacoes.csv");
    out2 << "ano;veiculo;fator impacto;titulo;autores;tipo;pontuacao\n";
    for (auto& p : todasPublicacoes) {
        int ano = p->getAno();      //Lista publicações dos dois anos anteriores ao ano de consulta com detalhes
        if (ano == anoConsulta - 1 || ano == anoConsulta - 2) {
            auto autores = p->getAutores();
            string listaAutores = autores[0];
            for (size_t i = 1; i < autores.size(); ++i) listaAutores += "," + autores[i];
            out2 << ano << ";" << p->getNomeVeiculo() << ";"
                 << fixed << setprecision(3) << p->getFatorImpacto() << ";"
                 << p->getTitulo() << ";" << listaAutores << ";"
                 << p->getTipo() << ";" << fixed << setprecision(3) << p->getPontuacao() << "\n";
        }
    }
    out2.close();

    // Liberação de memória
    for (auto& [cod, d] : docentes) delete d;
    for (auto& p : todasPublicacoes) delete p;

    //Mensagem final
    cout << "Relatórios gerados com sucesso na pasta '" << pasta << "/saida'\n";
    return 0;
}