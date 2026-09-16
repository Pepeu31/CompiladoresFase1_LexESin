/*
Para compilar no vscode use:
gcc miniLex.c -Wall -Og -g -o miniLex

-Wall: habilita todos avisos do compilador. Este modo indica possíveis erros cometidos no programa.
-Og: somente aplicar otimizações que não atrapalham debuging.
-g: informações para debug usando gdb
-o: output -- nome do executável gerado 
*/

// utilizando os elementos declarados do arquivo "miniLex.h"
#include "miniLex.h"

// variavel global
char *buffer ="algoritmo teste var inicio abc 'a' 12";
char lexema[20];
int contaLinha;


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
        else if ( info_atomo.atomo == CONSTCHAR)
            printf("| %c", info_atomo.atributo.ch);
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

        else if(isalpha(*buffer)) {// reconhece id
            reconhece_id(&info_atomo);
            if (strcmp(info_atomo.atributo.id, "algoritmo") == 0)
             info_atomo.atomo = ALGORITMO;

            else if (strcmp(info_atomo.atributo.id, "caractere") == 0)
            info_atomo.atomo = CARACTERE;

            else if (strcmp(info_atomo.atributo.id, "div") == 0)
             info_atomo.atomo = DIV;

            else if (strcmp(info_atomo.atributo.id, "e") == 0)
             info_atomo.atomo = E;

            else if (strcmp(info_atomo.atributo.id, "enquanto") == 0)
             info_atomo.atomo = ENQUANTO;

            else if (strcmp(info_atomo.atributo.id, "entao") == 0)
             info_atomo.atomo = ENTAO;

            else if (strcmp(info_atomo.atributo.id, "escreva") == 0)
             info_atomo.atomo = ESCREVA;

            else if (strcmp(info_atomo.atributo.id, "faca") == 0)
             info_atomo.atomo = FACA;

            else if (strcmp(info_atomo.atributo.id, "falso") == 0)
             info_atomo.atomo = FALSO;

            else if (strcmp(info_atomo.atributo.id, "fim") == 0)
             info_atomo.atomo = FIM;

            else if (strcmp(info_atomo.atributo.id, "funcao") == 0)
             info_atomo.atomo = FUNCAO;

            else if (strcmp(info_atomo.atributo.id, "identificador") == 0)
             info_atomo.atomo = IDENTIFICADOR;

            else if (strcmp(info_atomo.atributo.id, "inicio") == 0)
             info_atomo.atomo = INICIO;

            else if (strcmp(info_atomo.atributo.id, "inteiro") == 0)
             info_atomo.atomo = INTEIRO;

            else if (strcmp(info_atomo.atributo.id, "leia") == 0)
             info_atomo.atomo = LEIA;

            else if (strcmp(info_atomo.atributo.id, "logico") == 0)
             info_atomo.atomo = LOGICO;

            else if (strcmp(info_atomo.atributo.id, "mod") == 0)
             info_atomo.atomo = MOD;

            else if (strcmp(info_atomo.atributo.id, "ou") == 0)
             info_atomo.atomo = OU;

            else if (strcmp(info_atomo.atributo.id, "procedimento") == 0)
             info_atomo.atomo = PROCEDIMENTO;

            else if (strcmp(info_atomo.atributo.id, "se") == 0)
             info_atomo.atomo = SE;

            else if (strcmp(info_atomo.atributo.id, "senao") == 0)
             info_atomo.atomo = SENAO;

            else if (strcmp(info_atomo.atributo.id, "var") == 0)
             info_atomo.atomo = VAR;

            else if (strcmp(info_atomo.atributo.id, "verdadeiro") == 0)
             info_atomo.atomo = VERDADEIRO;
        }

        else if(*buffer == '\'') {
            reconhece_constchar(&info_atomo);
        }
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

void reconhece_constchar(TInfoAtomo *info_atomo) {
    info_atomo->atomo = ERRO;

    if(*buffer == '\'') {
        buffer++;
        goto q1;
    }
    return;

q1: 
    if(isascii(*buffer)) {
        info_atomo->atributo.ch = *buffer;
        buffer++;
        goto q2;
    }
    return;

q2:
    if(*buffer == '\'') {
        buffer++;
        goto q3;
    }
    return;

q3: 
    info_atomo->atomo = CONSTCHAR;
    return;

}
