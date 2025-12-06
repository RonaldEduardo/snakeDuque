#include <stdio.h>

#define MAX_SIZE 100
#define WIDTH 20
#define HEIGHT 10

typedef struct
{
    int x;
    int y;
} Coordinate;

typedef struct
{
    Coordinate body[MAX_SIZE];
    int head;
    int tail;
    int size;
} SnakeDeque;

void initDeque(SnakeDeque *s)
{
    s->head = 0;
    s->tail = 0;
    s->size = 0;
}

int pushFront(SnakeDeque *s, Coordinate c)
{
    if (s->size == MAX_SIZE)
    {
        return 1;
    }

    if (s->size == 0)
    {
        s->body[s->head] = c;
    }
    else
    {
        s->head = (s->head + 1) % MAX_SIZE;
        s->body[s->head] = c;
    }

    s->size++;
    return 0;
}

Coordinate popBack(SnakeDeque *s)
{
    Coordinate removedValue = {-1, -1};

    if (s->size == 0)
    {
        return removedValue;
    }

    removedValue = s->body[s->tail];
    s->tail = (s->tail + 1) % MAX_SIZE;

    s->size;

    return removedValue;
}

void renderBoard(SnakeDeque *s)
{
    char board[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            board[y][x] = '.';
        }
    }

    // pintar snake
    int current = s->tail;
    for (int i = 0; i < s->size; i++)
    {
        Coordinate c = s->body[current];
        // valida se a coordenada esta nos limite
        if (c.x >= 0 && c.x < WIDTH && c.y >= 0 && c.y < HEIGHT)
        {
            board[c.y][c.x] = '#'; // corinho
        }
        // avança o cursor
        current = (current + 1) % MAX_SIZE;
    }

    // cabeça
    Coordinate headCoord = s->body[s->head];
    if (headCoord.x >= 0 && headCoord.x < WIDTH && headCoord.y >= 0 && headCoord.y < HEIGHT)
    {
        board[headCoord.y][headCoord.x] = '@';
    }

    printf("\n\n--- JOGO SNAKE ---\n");
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            printf("%c ", board[y][x]); // Espaco extra para ficar quadrado
        }
        printf("\n");
    }
}

int main()
{
    SnakeDeque snake;
    initDeque(&snake); // endereço da memoria

    pushFront(&snake, (Coordinate){10, 5});
    pushFront(&snake, (Coordinate){11, 5});
    pushFront(&snake, (Coordinate){12, 5});

    // Desenha o estado inicial
    renderBoard(&snake);

    // Simula um movimento: anda para a direita (13, 5) e perde o rabo
    printf("\nMovendo a cobra...\n");
    pushFront(&snake, (Coordinate){13, 5});
    popBack(&snake);
    renderBoard(&snake);
    pushFront(&snake, (Coordinate){14, 5});
    popBack(&snake);
    renderBoard(&snake);
    pushFront(&snake, (Coordinate){15, 5});
    popBack(&snake);
    renderBoard(&snake);

    return 0;
}
