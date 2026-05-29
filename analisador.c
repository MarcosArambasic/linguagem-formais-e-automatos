/*
==================================================
Analisador Sintatico Recursivo Descendente baseado em Aula

GRUPO:
NOME: Arthur Silva Santana          - RA: 10420550
NOME: Daniel Monteiro Malacarne     - RA: 10420454
NOME: Marcos Arambasic R. da Silva  - RA: 10443260
NOME: Murillo Sakamoto              - RA: 10426242
==================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char entrada[1000];
int pos = 0;
char lookahead;
int erro = 0;

/* ============================================== */
//Pega o próximo símbolo
void nextChar()
{
    pos++;
    lookahead = entrada[pos];

    // Ignora espaços
    while (lookahead == ' ') {
        pos++;
        lookahead = entrada[pos];
    }
}

/* ============================================== */
//Função match - valida se símbolo é valido
int match(char t)
{
    if (lookahead == t) {
        nextChar();
        return 1;
    }
    return 0;
}

/* ============================================== */
//Função para tratar os erros
void trataErro(char msg[])
{
    if (erro)
        return;

    erro = 1;

    printf("\nERRO SINTATICO\n");
    printf("Mensagem: %s\n", msg);

    printf("\n%s\n", entrada);

    for (int i = 0; i < pos; i++)
        printf(" ");

    printf("^\n");

    if (lookahead == '\0')
        printf("Token encontrado: FIM DA ENTRADA\n");
    else
        printf("Token encontrado: '%c'\n", lookahead);
}

/* ============================================== */
//Pré-execução das funções dos símbolos não-terminais
int E();
int R();
int T();
int S();
int F();
int N();

/* ============================================== */
//Função não-terminal E
int E()
{
    if (!T()) return 0;
    if (!R()) return 0;
    return 1;
}

/* ============================================== */
//Função não-terminal R
int R()
{
    if (lookahead == '+') {
        match('+');

        if (!T()) {
            trataErro("Esperado termo apos '+'");
            return 0;
        }

        return R();
    }

    else if (lookahead == '-') {
        match('-');

        if (!T()) {
            trataErro("Esperado termo apos '-'");
            return 0;
        }

        return R();
    }

    return 1; // epsilon
}

/* ============================================== */
//Função não-terminal T
int T()
{
    if (!F()) return 0;
    if (!S()) return 0;
    return 1;
}

/* ============================================== */
//Função não-terminal S
int S()
{
    if (lookahead == '*') {
        match('*');

        if (!F()) {
            trataErro("Esperado fator apos '*'");
            return 0;
        }

        return S();
    }

    else if (lookahead == '/') {
        match('/');

        if (!F()) {
            trataErro("Esperado fator apos '/'");
            return 0;
        }

        return S();
    }

    return 1; // epsilon
}

/* ============================================== */
//Função não-terminal F
int F()
{
    if (lookahead == '(') {

        match('(');

        if (!E())
            return 0;

        if (!match(')')) {
            trataErro("')' esperado");
            return 0;
        }

        return 1;
    }

    else if (lookahead == '-') {

        match('-');

        if (!F()) {
            trataErro("Expressao apos '-' invalida");
            return 0;
        }

        return 1;
    }

    return N();
}

/* ============================================== */
//Função não-terminal N
int N()
{
    if (isdigit(lookahead)) {

        while (isdigit(lookahead)) {
            nextChar();
        }

        return 1;
    }

    trataErro("Numero esperado");
    return 0;
}

/* ============================================== */
//Função main para ler a expressão do arquivo entrada.txt e validação da expressão
    //IMPORTANTE - Código válido para entrada de apenas uma expressão
int main()
{
    FILE *arq;

    arq = fopen("entrada.txt", "r");

    if (arq == NULL) {
        printf("Erro ao abrir entrada.txt\n");
        return 1;
    }

    fgets(entrada, 1000, arq);
    fclose(arq);

    entrada[strcspn(entrada, "\n")] = '\0';

    lookahead = entrada[0];

    // Ignora espaços iniciais
    while (lookahead == ' ') {
        pos++;
        lookahead = entrada[pos];
    }

    printf("=================================\n");
    printf("ANALISADOR SINTATICO\n");
    printf("=================================\n");

    printf("\nExpressao lida:\n%s\n", entrada);

    printf("\nResultado:\n");

    if (E() && lookahead == '\0' && !erro) {
        printf("\nEXPRESSAO VALIDA\n");
    } else {
        if (!erro)
            trataErro("Expressao invalida");

        printf("\nEXPRESSAO INVALIDA\n");
    }

    return 0;
}