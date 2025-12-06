#include <stdio.h>
#include <stdlib.h>
#include "snake.h"

#define MAX_SIZE 100

struct Snake
{
    Coordinate corpo[MAX_SIZE];
    int cabeca;
    int rabo;
    int tam;
};

Snake *criarSnake(int x, int y)
{
    Snake *s = (Snake *)malloc(sizeof(Snake));

    if (s != NULL)
    {
        s->cabeca = 0;
        s->rabo = 0;
        s->tam = 0;
        // Inicializa a primeira peca
        s->corpo[0].x = x;
        s->corpo[0].y = y;
        s->tam++;
    }
    return s;
}
void liberarSnake(Snake *s)
{
    if (s != NULL)
        free(s);
}

int insereInicio(Snake *s, Coordinate c)
{
    if (s->tam == MAX_SIZE)
        return FALSE;

    s->cabeca = (s->cabeca + 1) % MAX_SIZE;
    s->corpo[s->cabeca] = c;
    s->tam++;

    return TRUE;
}

Coordinate removeFim(Snake *s)
{
    Coordinate removed = {-1, -1};
    if (s->tam == 0)
        return removed;

    removed = s->corpo[s->rabo];
    s->rabo = (s->rabo + 1) % MAX_SIZE;
    s->tam--;

    return removed;
}

Coordinate getCebeca(Snake *s)
{
    return s->corpo[s->cabeca];
}

Coordinate getRabo(Snake *s)
{
    return s->corpo[s->rabo];
}

int getSize(Snake *s)
{
    return s->tam;
}