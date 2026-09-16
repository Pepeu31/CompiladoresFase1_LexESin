#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h> // atof
#include <ctype.h> //isascii

// código interno atomo NUMERO
typedef enum{
    ERRO,
    IDENTIFICADOR,
    CONSTINT,
    CONSTCHAR,
    EOS
}TAtomo;

char *strAtomo[] = {"Erro lexico", "Identificador", "constint", "constchar", "Fim de buffer"};

// Estrutura para comunicar com o analisador sintatico
typedef struct{
    TAtomo atomo;
    int linha;
    union {
        int numero; // atributo do átomo *constint* (constante inteira)
        char id[16]; // atributo *identificador*
        char ch; // atributo do átomo *constchar* (constante caractere)
    } atributo;
}TInfoAtomo;

// declaração das funções 
void reconhece_id(TInfoAtomo *info_atomo);
void reconhece_constint(TInfoAtomo *info_atomo);
void reconhece_constchar(TInfoAtomo *info_atomo);
TInfoAtomo  obter_atomo(void);