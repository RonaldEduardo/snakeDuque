#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

// --- INICIO DO BLOCO CROSS-PLATFORM ---
#ifdef _WIN32
// SE ESTIVER NO WINDOWS
#include <conio.h>   // Para _kbhit() e _getch()
#include <windows.h> // Para Sleep()

// Mapeamos as funcoes do Windows para nomes padroes
#define SLEEP_MS(x) Sleep(x)
#define CLEAR_SCREEN system("cls")

// No Windows, kbhit ja existe como _kbhit, so precisamos renomear
int kbhit() { return _kbhit(); }
char getch_custom() { return _getch(); }

#else
// SE ESTIVER NO LINUX / MACOS
#include <termios.h>
#include <fcntl.h>
#include <unistd.h>

#define SLEEP_MS(x) usleep((x) * 1000) // usleep usa microssegundos
#define CLEAR_SCREEN printf("\033[H\033[J")

// Implementacao manual do kbhit para Linux
int kbhit(void)
{
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF)
    {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Wrapper para ler caractere no Linux
char getch_custom() { return getchar(); }

#endif
// --- FIM DO BLOCO CROSS-PLATFORM ---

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
int isSnakeAt(SnakeDeque *s, Coordinate c)
{
    int current = s->tail;
    for (int i = 0; i < s->size; i++)
    {
        if (s->body[current].x == c.x && s->body[current].y == c.y)
        {
            return 1;
        }
        current = (current + 1) % MAX_SIZE;
    }
    return 0;
}

Coordinate spawnFruit(SnakeDeque *s)
{
    Coordinate fruit;

    do
    {
        fruit.x = rand() % WIDTH;
        fruit.y = rand() % HEIGHT;
    } while (isSnakeAt(s, fruit));

    return fruit;
}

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
        return 0;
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
    return 1;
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

    s->size--;

    return removedValue;
}

void renderBoard(SnakeDeque *s, Coordinate fruit, int score)
{
    char board[HEIGHT][WIDTH];
    // clean
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            board[y][x] = '.';
        }
    }

    // fruit
    if (fruit.x >= 0 && fruit.x < WIDTH && fruit.y >= 0 && fruit.y < HEIGHT)
    {
        board[fruit.y][fruit.x] = '*';
    }

    // pintar snake
    int current = s->tail;
    for (int i = 0; i < s->size; i++)
    {
        Coordinate c = s->body[current];
        // valida se a coordenada esta nos limite
        if (c.x >= 0 && c.x < WIDTH && c.y >= 0 && c.y < HEIGHT)
        {
            board[c.y][c.x] = 'O'; // corinho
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

    printf("\n\n-SCORE------- JOGO SNAKE -------%d-\n", score);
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
    srand(time(NULL));
    // 1. Inicializacao
    SnakeDeque snake;
    initDeque(&snake);

    // Comecamos no centro
    pushFront(&snake, (Coordinate){WIDTH / 2, HEIGHT / 2});

    // Definimos uma direcao inicial (ex: andando para a direita)
    // dx=1, dy=0 significa: x aumenta 1 (direita), y nao muda.
    int dx = 1;
    int dy = 0;

    Coordinate fruit = spawnFruit(&snake);
    int score = 0;
    // 2. O Loop Infinito (O Coracao do Jogo)
    while (1)
    {
        CLEAR_SCREEN;

        // --- B. DESENHAR (RENDER) ---
        renderBoard(&snake, fruit, score);

        if (kbhit())
        {
            char key = getch_custom();
            if (key == 'w' && dy == 0)
            {
                dx = 0;
                dy = -1;
            }
            else if (key == 's' && dy == 0)
            {
                dx = 0;
                dy = 1;
            }
            else if (key == 'a' && dx == 0)
            {
                dx = -1;
                dy = 0;
            }
            else if (key == 'd' && dx == 0)
            {
                dx = 1;
                dy = 0;
            }
        }

        // --- C. ATUALIZAR ESTADO (UPDATE) ---
        Coordinate currentHead = snake.body[snake.head];
        Coordinate newHead;
        newHead.x = (currentHead.x + dx + WIDTH) % WIDTH;
        newHead.y = (currentHead.y + dy + HEIGHT) % HEIGHT;

        if (isSnakeAt(&snake, newHead))
        {
            printf("\n\n GAME OVER! \n\n");
            SLEEP_MS(2000);
            break;
        }

        if (newHead.x == fruit.x && newHead.y == fruit.y)
        {
            pushFront(&snake, newHead);
            score += 10;
            fruit = spawnFruit(&snake);
        }
        else
        {
            pushFront(&snake, newHead);
            popBack(&snake);
        }

        // --- D. CONTROLE DE TEMPO ---
        SLEEP_MS(200);
    }

    return 0;
}
