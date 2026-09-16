/*
Para compilar no vscode use:
gcc miniLex.c -Wall -Og -g -o miniLex

-Wall: habilita todos avisos do compilador. Este modo indica possíveis erros cometidos no programa.
-Og: somente aplicar otimizações que não atrapalham debuging.
-g: informações para debug usando gdb
-o: output -- nome do executável gerado 
*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h> // atof

// código interno atomo NUMERO
typedef enum{
    ERRO,
    IDENTIFICADOR,
    CONSTINT,
    EOS
}TAtomo;

char *strAtomo[] = {"Erro lexico", "Identificador", "constint", "Fim de buffer"};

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

// variavel global
char *buffer ="12E+5";
char lexema[20];
int contaLinha;
void reconhece_id(TInfoAtomo *info_atomo);
void reconhece_constint(TInfoAtomo *info_atomo);
TInfoAtomo  obter_atomo(void);

int main(){
    printf("Analisando: %s \n\n",buffer);
    TInfoAtomo info_atomo;
    info_atomo.atomo = ERRO;
    // local para o analisador lexico
    contaLinha=1;
    while( info_atomo.atomo != EOS ){
        // essa funcao sera chamada pelo analisador sintatico
        info_atomo = obter_atomo();
        
        printf("%d# %s ",info_atomo.linha, strAtomo[info_atomo.atomo] );
        if( info_atomo.atomo == IDENTIFICADOR )
            printf("| %s", info_atomo.atributo.id);
        else if( info_atomo.atomo == CONSTINT)
            printf("| %d", info_atomo.atributo.numero);
        else if( info_atomo.atomo == ERRO )
            break;
        printf("\n");
        
    }

    printf("fim de programa.\n");

    return 0;
}

TInfoAtomo  obter_atomo(void){
    TInfoAtomo info_atomo;
    info_atomo.atomo = ERRO;
    // elimina espacos, faz a contagem de linhas 
    while(*buffer == ' ' || *buffer == '\n' || *buffer == '\t' || *buffer == '\r'){
        if(*buffer == '\n')
            contaLinha++; // variavel do lexico
        buffer++; 
    }

    if(*buffer == 0) // final de buffer
            info_atomo.atomo = EOS;
        else if( isdigit(*buffer)) // reconhece numero
            reconhece_constint(&info_atomo);
        else if(isalpha(*buffer)) // reconhece id
            reconhece_id(&info_atomo);
        // else if(*buffer == '*'){
        //     info_atomo.atomo = MULT;
        //     buffer++;
        // }
        // else if(*buffer == '+'){
        //     info_atomo.atomo = SOMA;
        //     buffer++;
        // }

        info_atomo.linha = contaLinha;
        return info_atomo;
}



// letra → a|b|...|z|A|B|...|Z|
// digito → 0|1|...|9
// identifier → letra(letra| _ |digito)*
void reconhece_id (TInfoAtomo *info_atomo) {
    int tam = 0;
    info_atomo->atomo = ERRO;
    
    if( isalpha(*buffer)) {
        info_atomo->atributo.id[tam] = *buffer;
        tam++;
        buffer++;
        goto q1;
    } 
    
    return;

    q1: 
        if( isalpha(*buffer) || isdigit(*buffer) || *buffer == '_' ) {
            if (tam < 15) {
                info_atomo->atributo.id[tam] = *buffer;
            }
            tam++;
            buffer++;
            goto q1;
        } 

        if(tam > 15) {
            return;
        }
        info_atomo->atributo.id[tam] = '\0';
        info_atomo->atomo = IDENTIFICADOR;
        return;



}

// constint → digito+((E(+|ε)digito+)|ε)
void reconhece_constint(TInfoAtomo *info_atomo) {
     int expo = 0;
    info_atomo->atomo = ERRO;


    if(isdigit(*buffer)) {
    info_atomo->atributo.numero = *buffer  - '0';
    buffer++;
    goto q1;

    }

q1:
    if(isdigit(*buffer)) {
        info_atomo->atributo.numero =
            info_atomo->atributo.numero * 10 + (*buffer - '0');

        buffer++;
        goto q1;
    }

    else if (*buffer == 'E' || *buffer == 'e') {
    buffer++;
    goto q2;
    }
    info_atomo->atomo = CONSTINT;
    return;

q2: 
    // Implementar q2 = (+|ε), q3 = digito+ e q4 = digito ou aceita.

    if (*buffer == '+') {
        buffer++;
        goto q3;
    }

    if (isdigit(*buffer)) {
        expo = *buffer - '0';
        buffer++;
        goto q4;
    }

    return;

q3: 
    if(isdigit(*buffer)) {
        expo = *buffer - '0';
        buffer++;
        goto q4;
    }
    return;

q4: 
    if(isdigit(*buffer)) {
        expo = expo * 10 + (*buffer - '0');
        buffer++;
        goto q4;
    }

    goto q5;

q5:
    if (expo > 0) {
        info_atomo->atributo.numero *= 10;
        expo--;
        goto q5;
    }

        info_atomo->atomo = CONSTINT;
        return;
}
