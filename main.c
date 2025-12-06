#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 100

typeof struct
{
    int x;
    int y;
} Cordinate;

typedef struct
{
    Condinate body[MAX_SIZE];
    int head;
    int tail;
    int size;
} SnakeDeque;
