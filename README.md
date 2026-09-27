# CompiladoresFase1_LexESin

O Projeto a seguir consiste em um projeto da matéria de Compiladores, onde consiste na montagem da primeira parte de um compiladores, sendo a implementação de um analisador sintático e um analisador léxico. Esse projeto foi desenvolvido utilizando o Visual Studio Code, e utilizando puramente a linguagem C. 

# Como Executar/Utilizar? 

Para a execução do código, devido a decisão de organizar o código em diferentes arquivos, a
maneira para se executar o arquivo é através da execução dos dois comando a seguir:

1. "gcc -Wall -Wno-unused-result -g -Og miniLex.c ASDR.c -o compilador"<br><br>
1. "./compilador nome_do_arquivo_de_Teste.txt"

<b>Exemplo</b>: 
./compilador teste2.txt

# Overview:

  Dentro do arquivo ".txt", contendo o bloco de código seguindo a gramática da linguagem Portugol, ela será analisada pelos arquivos representando os analisadores léxico e sintático.<br><br>
Por fim, o código irá imprimir a identificação de cada um dos elementos, e suas respectivas linhas, baseado na gramática a seguir, e irá relatar se o código segue lexicalmente e sintáticamente a gramática. Caso contrário, será impresso o tipo do erro (léxico ou sintático),além de mostrar o átomo que foi identificado e qual era desejado pelo compilador, resultando no fim da execução. 

# Gramática da linguagem Portugol (Texto pelo professor: Fabio Lubacheski): 
A sintaxe da linguagem Portugol é descrita por uma gramática na notação EBNF, vale ressaltar que a notação EBNF
utiliza os símbolos especiais |, {, }, [, ] (, ) na sua metalinguagem1
. Os <não-terminais> da gramática são
nomes entre parênteses angulares < e > e os símbolos terminais (átomos do analisador léxico) estão em negrito
ou entre apóstrofos (Ex: ‘;’), observe que os símbolos especiais da notação EBNF estão em vermelho (ex: {, }) e
os terminais em apóstrofo (ex: ‘{’ e ‘}’). A construção {  } denotará a repetição da cadeia  zero, uma ou mais
vezes (
*) e [ β ] é equivalente a β|λ, ou seja, indica que a cadeia β é opcional. Considere que o símbolo inicial da
gramática é <programa>:<br><br>
<programa> ::= algoritmo identificador ‘;’ <bloco> ‘.’<br>
<bloco> ::= <declaração_variáveis> <declaração_de_rotinas> <comando_composto><br>
<declaração_variáveis> ::= [ var <lista_variaveis> ‘;’ { <lista_variaveis> ‘;’ } ]<br>
<lista_variaveis> ::= identificador { ‘,’ identificador } ‘:’ <tipo><br>
<declaracao_de_rotinas> ::= { <declaração_de_função>|<declaração_de_procedimento> }<br>
<declaração_de_função> ::= funcao <tipo> identificador <parametros_formais><br>
<declaracao_de_variaveis> <comando_composto><br>
<declaracao_de_procedimento> ::= procedimento identificador <parametros_formais><br>
<declaracao_de_variaveis> <comando_composto><br>
<tipo> ::= caractere | inteiro | logico<br>
<parâmetros_formais> ::= ‘(’ <parâmetro
_
formal> { ‘;’ parâmetro
_
formal } ‘)’ |
‘(’ ‘)’<br>
<parâmetro_formal> ::= [var] <lista_variaveis><br>
<comando_composto> ::= inicio <comando> { ‘;’ <comando> } fim<br>
<comando> ::= <comando_atribuição> |
<comando_entrada> |
<comando_saida> |
<comando_condicional> |
<comando_repeticao> |
<chamada_procedimento> |
<comando_composto><br>
<comando_atribuição> ::= identificador ‘:=’ <expressão><br>
<comando_entrada> ::= leia ‘(’ identificador { ‘
,’ identificador } ‘)’<br>
<comando_saida> ::= escreva ‘(’ <lista_expressão> ‘)’<br>
<comando_condicional> ::= se <expressão> entao <comando> [ senao <comando> ]<br>
<comando_repeticao> ::= enquanto <expressão> faca <comando><br>
<chamada_procedimento> ::= identificador [ ‘(’ <lista_expressão> ‘)’ ]<br>
<lista_expressão> ::= <expressão> { ‘,’ <expressão> }<br>
<expressão> ::= <expressão_simples> [ <operador_relacional> <expressão_simples> ]<br>
<operador_relacional> ::= ‘<>’ | ‘<’ | ‘<=’ | ‘>=’ | ‘>’ | ‘=’<br>
<expressão_simples> ::= <termo> { <operador_adição> <termo> }<br>
<operador_adição> ::= ‘+’ | ‘-
’ | mod | ou
<termo> ::= <fator> { <operador_multiplicação> <fator> }<br>
<operador_multiplicação> ::= ‘*’ | div | e<br>
<fator> ::= identificador [ ‘(’ <lista_expressão> ‘)’ ] | constint | constchar |‘(’ <expressão> ‘)’ | ( ‘+’ | ‘-’ | nao ) <fator> | verdadeiro | falso<br>

# Exemplo de Entrada e Saída: 
- Arquivo fonte de entrada:<br><br>
{-<br>
programa le dois numeros inteiros e encontra o maior<br>
-}<br>
algoritmo ex1;<br>
var num_1, NUM_2:inteiro; maior:inteiro; tEste:caractere;<br>
inicio<br>
leia(Num_1,Num_2);<br>
Se Num_1 > Num_2 entao<br>
maior := num_1<br>
SEnao<br>
maior := num_2;<br>
Teste := ‘f’; {- so pra testar o char -}<br>
escreva(maior) {- imprime o maior valor -}<br>
fim.<br><br>

- Saída do compilador na tela:<br><br>
#1:comentario<br>
#4:algoritmo<br>
#4:identificador: ex1<br>
#4:ponto_virgula<br>
#5:var<br>
#5:identificador: num_1<br>
#5:virgula<br>
#5:identificador: NUM_2<br>
#5:dois_pontos<br>
#5:inteiro<br>
#5:ponto_virgula<br>
#5:identificador: maior<br>
#5:dois_pontos<br>
#5:inteiro<br>
#5:ponto_virgula<br>
#5:identificador: tEste<br>
#5:dois_pontos<br>
#5:caractere<br>
#5:ponto_virgula<br>
#6:inicio<br>
...<br>
14 linhas analisadas, programa sintaticamente correto<br>

