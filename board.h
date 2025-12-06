#ifndef BOARD_H
#define BOARD_H

#include "types.h"
#include "snake.h"

#define WIDTH 20
#define HEIGHT 10

#define ENTITY_EMPTY 0
#define ENTITY_SNAKE 1
#define ENTITY_FRUIT 2

typedef struct Board Board;

Board *criarBoard();
void liberarBoard(Board *b);

void put(Board *b, Coordinate c, int type);
int getBoard(Board *b, Coordinate c);
void remover(Board *b, Coordinate c);

void renderizar(Board *b, Snake *s, int score);
Coordinate spawnFruit(Board *b);

#endif