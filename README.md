📊 Sistema de Avaliação Docente - PPGEE



* Projeto desenvolvido para a disciplina de Programação Orientada a Objetos (Engenharia Elétrica - UFES) para automatizar o cálculo de pontuação e critérios de recredenciamento de professores.



🛠️ Funcionalidades



* Processamento de Dados: Leitura e parsing de arquivos .csv (Docentes, Ocorrências e Publicações).



* Cálculo Automático: Soma de pontuações baseada em fator de impacto e tipo de publicação (Periódico vs. Conferência).



* Lógica de Recredenciamento: Verificação de critérios como idade (PPS), tempo de programa (PPJ), licenças e cargo de coordenação.



* Geração de Relatórios: Exportação de arquivos de saída com os resultados finais por docente.



💻 Conceitos de POO Aplicados



* Encapsulamento: Uso de classes com atributos privados e métodos de acesso (Getters/Setters).



* Sobrecarga de Operadores: Comparação de datas simplificada através da sobrecarga de operadores lógicos (<, <=, ==, >=).



* Coleções e Mapeamento: Uso de std::vector e std::map para gerenciamento eficiente de objetos em memória.



* Modularização: Separação de responsabilidades em múltiplos arquivos de cabeçalho (.hpp) e implementação (.cpp).



🚀 Como Executar



* O projeto inclui um Makefile para facilitar a compilação.



Bash

&#x09;# Compilar o projeto

&#x09;make all



&#x09;# Executar o programa

&#x09;./prog

