#ifndef SNAKE_H
#define SNAKE_H

#define MAXTAM 10
typedef struct snake Snake;

typedef struct
{
    int chave;
    char corpo;
} Corpo;

Snake *cria();
void libera(Snake *s);
int tamanho(Snake *s);
int cheio(Snake *s);
int vazio(Snake *s);

int insereInicio(Snake *s, int chave);
int insereFim(Snake *s, int chave);

int removeInicio(Snake *s, int *chave);
int removeFim(Snake *s, int *chave);

void imprime(Snake *s);

#endif