#include <stdio.h>
#include <stdlib.h>
#include "board.h"

#define SIZE_TABLE (WIDTH * HEIGHT)

struct Board
{
    int grid[SIZE_TABLE];
    int emptyCells[SIZE_TABLE];
    int emptyCount;
    Coordinate fruitPos;
};

int hashFun(Coordinate c)
{
    return (c.y * WIDTH) + c.x;
}

Board *criarBoard()
{
    Board *b = (Board *)malloc(sizeof(Board));

    for (int i = 0; i < SIZE_TABLE; i++)
    {
        b->grid[i] = ENTITY_EMPTY;
    }

    return b;
}

void liberarBoard(Board *b)
{
    if (b != NULL)
        free(b);
}

void put(Board *b, Coordinate c, int type)
{
    if (c.x >= 0 && c.x < WIDTH && c.y >= 0 && c.y < HEIGHT)
    {
        int index = hashFun(c);
        b->grid[index] = type;
    }
}

int getBoard(Board *b, Coordinate c)
{
    if (c.x < 0 || c.x >= WIDTH || c.y < 0 || c.y >= HEIGHT)
        return -1;
    int index = hashFun(c);
    return b->grid[index];
}

void remover(Board *b, Coordinate c)
{
    put(b, c, ENTITY_EMPTY);
}

Coordinate spawnFruit(Board *b)
{
    Coordinate f;
    do
    {
        f.x = rand() % WIDTH;
        f.y = rand() % HEIGHT;
    } while (getBoard(b, f) != ENTITY_EMPTY);

    b->fruitPos = f;
    put(b, f, ENTITY_FRUIT);

    return f;
}

void renderizar(Board *b, Snake *s, int score)
{
    printf("\n\n-SCORE: %d -- JOGO SNAKE TAD --\n", score);
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            Coordinate current = {x, y};
            int entity = getBoard(b, current);

            if (current.x == b->fruitPos.x && current.y == b->fruitPos.y)
            {
                printf("* ");
            }
            else if (entity == ENTITY_SNAKE)
            {
                Coordinate head = getCebeca(s);
                Coordinate tail = getRabo(s);

                if (head.x == x && head.y == y)
                    printf("@ ");
                else if (tail.x == x && tail.y == y)
                    printf("& ");
                else
                    printf("O ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }
}