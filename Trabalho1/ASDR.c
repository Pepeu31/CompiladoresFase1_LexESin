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
TInfoAtomo next_info_atomo;

// prototipacao de funcao
void programa(); 
void bloco();
void declaracao_variaveis();
void declaracao_de_rotinas();
void comando_composto();
void lista_variaveis();
void declaracao_de_funcao();
void declaracao_de_procedimento();
void tipo();
void parametros_formais();
void parametro_formal();
void comando();
void comando_atribuicao();
void comando_entrada(); 
void comando_saida(); 
void comando_condicional();
void comando_repeticao();
void lista_expressao();
void chamada_procedimento();
void consome( TAtomo atomo );

int main(){
    // Primeria chamada para inicial o Lookahead
    info_atomo = obter_atomo();
    next_info_atomo = obter_atomo();
    lookahead = info_atomo.atomo;

    consome(EOS);

    printf("Analise sintatica concluida sem erros.\n");

    return 0;
}
void consome( TAtomo atomo){
    if( lookahead == atomo ) {
       info_atomo = next_info_atomo;
       next_info_atomo = obter_atomo();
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
    declaracao_variaveis();
    declaracao_de_rotinas();
    comando_composto();
}

// <declaração_variáveis> ::= [ var <lista_variaveis> ‘;’ { <lista_variaveis> ‘;’ } ]

void declaracao_variaveis() {
    if(lookahead == VAR) {
        consome(VAR);
        lista_variaveis();
        consome(PONTOE_VIRGULA);

        while(lookahead == IDENTIFICADOR) {
            lista_variaveis();
            consome(PONTOE_VIRGULA);
        }
    }
    
}

//<lista_variaveis> ::= identificador { ‘,’ identificador } ‘:’ <tipo>
void lista_variaveis() {
    consome(IDENTIFICADOR);
    while(lookahead == VIRGULA) {
        consome(VIRGULA);
        consome(IDENTIFICADOR);
    }
    consome(DOIS_PONTOS);
    tipo();
}

// <declaracao_de_rotinas> ::= { <declaração_de_função>|<declaração_de_procedimento> }
void declaracao_de_rotinas() {
    while(lookahead == FUNCAO || lookahead == PROCEDIMENTO) {
        if(lookahead == FUNCAO) {
            declaracao_de_funcao();
        }
        else {
            declaracao_de_procedimento();
        }
    }
}

// <declaração_de_função> ::= funcao <tipo> identificador <parametros_formais> <declaracao_de_variaveis> <comando_composto>
void declaracao_de_funcao() {
    consome(FUNCAO);
    tipo();
    consome(IDENTIFICADOR);
    parametros_formais();
    declaracao_variaveis();
    comando_composto();
}

// <declaracao_de_procedimento> ::= procedimento identificador <parametros_formais> <declaracao_de_variaveis> <comando_composto>
void declaracao_de_procedimento() {
    consome(PROCEDIMENTO);
    consome(IDENTIFICADOR);
    parametros_formais();
    declaracao_variaveis();
    comando_composto();
}

// <tipo> ::= caractere | inteiro | logico
void tipo() {
    switch (lookahead)
    {
    case CARACTERE:
        consome(CARACTERE);
        break;

    case INTEIRO:
        consome(INTEIRO);
        break;
    case LOGICO:
        consome(LOGICO);
        break;
    default:
    // OBS: Implementar erro sintático 
        break;
    }
}

// <parâmetros_formais> ::= ‘(’ <parâmetro_formal> { ‘;’ parâmetro_formal } ‘)’ |‘(’ ‘)’
void parametros_formais(){
    consome(ABR_PARENTESES);
    if(lookahead != FECH_PARENTESES) {
        parametro_formal();
        while (lookahead == PONTOE_VIRGULA)
        {
            consome(PONTOE_VIRGULA);
            parametro_formal();
        }
    }
    consome(FECH_PARENTESES);
}

// <parâmetro_formal> ::= [var] <lista_variaveis>
void parametro_formal() {
    if(lookahead == VAR) {
        consome(VAR);
    }
    lista_variaveis();
}

// <comando_composto> ::= inicio <comando> { ‘;’ <comando> } fim
void comando_composto() {
    consome(INICIO);
    comando();
    while (lookahead == PONTOE_VIRGULA)
    {
        consome(PONTOE_VIRGULA);
        comando();
    }
    consome(FIM);
}

/* <comando> ::= <comando_atribuição> |
<comando_entrada> |
<comando_saida> |
<comando_condicional> |
<comando_repeticao> |
<chamada_procedimento> |
<comando_composto> */
void comando() {
    switch (lookahead)
    {
    case LEIA:
        comando_entrada();
        break;
    case ESCREVA: 
        comando_saida();
        break;
    case SE:
        comando_condicional();
        break;
    case ENQUANTO:
        comando_repeticao();
        break;
    case IDENTIFICADOR:
        
        if(next_info_atomo.atomo == ABR_PARENTESES) {
            chamada_procedimento();
        }
        else if (next_info_atomo.atomo == ATRIBUICAO){
            comando_atribuicao();
        }
        break;
    case INICIO:
        comando_composto();
        break;
    default:
    // OBS2: Implementar erro sintático 
        break;
    }
}

// <comando_atribuição> ::= identificador ‘:=’ <expressão>
void comando_atribuicao() {
    consome(IDENTIFICADOR);
    consome(ATRIBUICAO);
    expressao();
}

// <comando_entrada> ::= leia ‘(’ identificador { ‘,’ identificador } ‘)’
void comando_entrada() {
    consome(LEIA);
    consome(ABR_PARENTESES);
    consome(IDENTIFICADOR);
    while (lookahead == VIRGULA)
    {
        consome(VIRGULA);
        consome(IDENTIFICADOR);
    }
    consome(FECH_PARENTESES);
    
}

// <comando_saida> ::= escreva ‘(’ <lista_expressão> ‘)’
void comando_saida() {
    consome(ESCREVA);
    consome(ABR_PARENTESES);
    lista_expressao();
    consome(FECH_PARENTESES);
}

// <comando_condicional> ::= se <expressão> entao <comando> [ senao <comando> ]
void comando_condicional() {
    consome(SE);
    expressao();
    consome(ENTAO);
    comando();
    if(lookahead == SENAO) {
        consome(SENAO);
        comando();
    }
}

// <comando_repeticao> ::= enquanto <expressão> faca <comando>
void comando_repeticao() {
    consome(ENQUANTO);
    expressao();
    consome(FACA);
    comando();
}

// <chamada_procedimento> ::= identificador [ ‘(’ <lista_expressão> ‘)’ ]
void chamada_procedimento() {
    consome(IDENTIFICADOR);
    if(lookahead == ABR_PARENTESES) {
        consome(ABR_PARENTESES);
        lista_expressao();
        consome(FECH_PARENTESES);
    }
}

// <lista_expressão> ::= <expressão> { ‘,’ <expressão> }
void lista_expressao() {
    expressao();
    while(lookahead == VIRGULA) {
        consome(VIRGULA);
        expressao();
    }
}