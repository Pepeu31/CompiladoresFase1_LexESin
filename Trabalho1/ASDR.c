/*
Primeira versao do analisador sintatico.

gcc miniLex.c ASDR.c -Wall -Og -g -o compilador

*/

#include "miniLex.h"
#include <stdio.h>
#include <stdlib.h>


// variavel global do analisador sintatico
TAtomo lookahead;
TInfoAtomo info_atomo;

// prototipacao de funcao
void programa(); 
void bloco();
// void declaracao_variaveis();
// void decalracao_de_rotinas();
// void comando_composto();
void consome( TAtomo atomo );

int main(){
    // Primeria chamada para inicial o Lookahead
    info_atomo = obter_atomo();
    lookahead = info_atomo.atomo;

    consome(EOS);

    printf("Analise sintatica concluida sem erros.\n");

    return 0;
}
void consome( TAtomo atomo){
    if( lookahead == atomo ) {
       info_atomo = obter_atomo();
        lookahead = info_atomo.atomo; 
    }  

    else{
        // tratador de erros
        printf("Erro sintatico: esperado [%c] encontrado [%c]\n",atomo,lookahead);
        exit(1);
    }
}

// <programa> ::= algoritmo identificador ‘;’ <bloco> ‘.’
void programa(){
    consome(ALGORITMO);
    consome(IDENTIFICADOR);
    consome(PONTOE_VIRGULA);
    bloco();
}

// <bloco> ::= <declaração_variáveis> <declaração_de_rotinas> <comando_composto>
void bloco() {
    // declaracao_variaveis();
    // decalracao_de_rotinas();
    // comando_composto();
}

// <declaração_variáveis> ::= [ var <lista_variaveis> ‘;’ { <lista_variaveis> ‘;’ } ]