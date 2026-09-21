/*
Primeira versao do analisador sintatico.

gcc ASDR2.c -o ASDR2
*/

#include "miniLex.h"
#include <stdio.h>
#include <stdlib.h>


// variavel global do analisador sintatico
TAtomo lookahead;
TInfoAtomo info_atomo;

// E ::= a | b | +EE | *EE
void E(); // prototipacao de funcao
void consome( char atomo );

int main(){
    info_atomo = obter_atomo();
    lookahead = info_atomo.atomo;
    E(); // chama o simbolo inicial da gramatica

    consome('\0');

    printf("fim de programa.\n");

    return 0;
}

// E ::= a | b | +EE | *EE
void E(){
    switch( lookahead ){
        case '+':
            consome('+');
            E();E();
            break;
        case '*':
            consome('*');
            E();E();
            break;
        case 'a':
            consome('a');
            break;
        default:
            consome('b');

    }


}