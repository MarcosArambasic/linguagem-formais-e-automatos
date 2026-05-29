/*
==================================================
Analisador Sintatico Recursivo Descendente
Modelo baseado exatamente nas aulas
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

void nextChar()
{
    pos++;
    lookahead = entrada[pos];
}

/* ============================================== */

int match(char t)
{
    if (lookahead == t) {

        nextChar();
        return 1;
    }

    return 0;
}

/* ============================================== */

void trataErro(char msg[])
{
    int i;

    if (erro)
        return;

    erro = 1;

    printf("\nERRO SINTATICO\n");
    printf("Mensagem: %s\n", msg);

    printf("\n%s\n", entrada);

    for (i = 0; i < pos; i++)
        printf(" ");

    printf("^\n");

    if (lookahead == '\0')
        printf("Token encontrado: FIM DA ENTRADA\n");
    else
        printf("Token encontrado: '%c'\n", lookahead);
}


int E();
int R();

int T();
int S();

int F();

int N();

/* ============================================== */

int E()
{
    if (T() && R())
        return 1;
    else
        return 0;
}

/* ============================================== */

int R()
{
    if (lookahead == '+') {

        if (match('+') &&
            T() &&
            R())

            return 1;

        else
            return 0;
    }

    else if (lookahead == '-') {

        if (match('-') &&
            T() &&
            R())

            return 1;

        else
            return 0;
    }

    else {

        return 1;
    }
}

/* ============================================== */

int T()
{
    if (F() && S())
        return 1;
    else
        return 0;
}

/* ============================================== */

int S()
{
    if (lookahead == '*') {

        if (match('*') &&
            F() &&
            S())

            return 1;

        else
            return 0;
    }

    else if (lookahead == '/') {

        if (match('/') &&
            F() &&
            S())

            return 1;

        else
            return 0;
    }

    else {

        return 1;
    }
}

/* ============================================== */

int F()
{
    if (lookahead == '(') {

        if (match('(') &&
            E() &&
            match(')'))

            return 1;

        else {

            trataErro("')' esperado");
            return 0;
        }
    }

    else if (lookahead == '-') {

        if (match('-') &&
            F())

            return 1;

        else {

            trataErro("Expressao invalida");
            return 0;
        }
    }

    else {

        return N();
    }
}

/* ============================================== */

int N()
{
    if (isdigit(lookahead)) {

        while (isdigit(lookahead)) {

            nextChar();
        }

        return 1;
    }

    else {

        trataErro("Numero esperado");
        return 0;
    }
}

/* ============================================== */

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

    printf("=================================\n");
    printf("ANALISADOR SINTATICO\n");
    printf("=================================\n");

    printf("\nExpressao lida:\n");
    printf("%s\n", entrada);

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
