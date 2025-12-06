#include <stdio.h>
#include <stdlib.h>
#include "snake.h"

struct snake
{
    Corpo membros[MAXTAM];
    int inicio;
    int final;
    int qtd;
};

Snake *cria()
{
    Snake *s = malloc(sizeof(Snake));

    if (s != NULL)
    {
        s->inicio = 0;
        s->final = 0;
        s->qtd = 0;
    }

    return s;
};

void libera(Snake *s)
{
    free(s);
}

int tamanho(Snake *s)
{
    return s->qtd;
}

int cheio(Snake *s)
{
    return s->qtd == MAXTAM;
}

int vazio(Snake *s)
{
    return s->qtd == 0;
}

int insereInicio(Snake *s, int chave)
{
    if (cheio(s))
        return 0;
    s->inicio--;
    if (s->inicio)
    {
        s->inicio = MAXTAM - 1;
    }

    s->membros[s->inicio].chave = chave;
    s->qtd++;
    return 1;
    int insereFim(Snake * s, int chave);

    int removeInicio(Snake * s, int *chave);
    int removeFim(Snake * s, int *chave);

    void imprime(Snake * s);