#include <stdio.h>

#define MAX_SIZE 100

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

int main()
{
    SnakeDeque snake;
    initDeque(&snake); // endereço da memoria

    // Teste 1: Adicionar 3 peças
    printf("Adicionando: (1,1), (1,2), (1,3)\n");
    pushFront(&snake, (Coordinate){1, 1});
    pushFront(&snake, (Coordinate){1, 2});
    pushFront(&snake, (Coordinate){1, 3});

    printf("Tamanho atual: %d\n", snake.size);
    printf("Cabeca no indice: %d | Rabo no indice: %d\n", snake.head, snake.tail);

    // Teste 2: O Movimento (Remove o rabo)
    Coordinate removed = popBack(&snake);
    printf("\nRemovido rabo: (%d, %d)\n", removed.x, removed.y);

    printf("Tamanho atual: %d\n", snake.size);
    printf("Cabeca no indice: %d | Rabo no indice: %d\n", snake.head, snake.tail);

    return 0;
}
