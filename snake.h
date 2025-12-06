#ifndef SNAKE_H
#define SNAKE_H
#include "types.h"

#define MAXTAM 10
typedef struct Snake Snake;

Snake *criarSnake(int x, int y);
void liberarSnake(Snake *s);
int tamanho(Snake *s);
int cheio(Snake *s);
int vazio(Snake *s);

int insereInicio(Snake *s, Coordinate c);
int insereFim(Snake *s, Coordinate c);

int removeInicio(Snake *s);
Coordinate removeFim(Snake *s);

Coordinate getCebeca(Snake *s);
Coordinate getRabo(Snake *s);
int getSize(Snake *s);

#endif