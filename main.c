#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#define SLEEP_MS(x) Sleep(x)
#define CLEAR_SCREEN system("cls")
int kbhit() { return _kbhit(); }
char getch_custom() { return _getch(); }
#else
#include <termios.h>
#include <fcntl.h>
#define SLEEP_MS(x) usleep((x) * 1000)
#define CLEAR_SCREEN printf("\033[H\033[J")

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

char getch_custom()
{
    struct termios oldt, newt;
    char ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return ch;
}
#endif

#include "types.h"
#include "snake.h"
#include "board.h"

typedef struct
{
    Snake *snake;
    Board *board;
    Coordinate fruit;
    int score;
    int running;
    int speed;
    int nivel;
    int isDificult;
    int dx;
    int dy;
} GameState;

void movimentacao(GameState *state)
{
    if (kbhit())
    {
        char key = getch_custom();

        if (key == 27)
        {
            getch_custom();
            key = getch_custom();

            if (key == 65 && state->dy == 0)
            {
                state->dx = 0;
                state->dy = -1;
            }
            else if (key == 66 && state->dy == 0)
            {
                state->dx = 0;
                state->dy = 1;
            }
            else if (key == 68 && state->dx == 0)
            {
                state->dx = -1;
                state->dy = 0;
            }
            else if (key == 67 && state->dx == 0)
            {
                state->dx = 1;
                state->dy = 0;
            }
        }
        else if (key == 'w' && state->dy == 0)
        {
            state->dx = 0;
            state->dy = -1;
        }
        else if (key == 's' && state->dy == 0)
        {
            state->dx = 0;
            state->dy = 1;
        }
        else if (key == 'a' && state->dx == 0)
        {
            state->dx = -1;
            state->dy = 0;
        }
        else if (key == 'd' && state->dx == 0)
        {
            state->dx = 1;
            state->dy = 0;
        }
    }
}

void game(GameState *state)
{
    CLEAR_SCREEN;

    renderizar(state->board, state->snake, state->score);

    movimentacao(state);

    Coordinate currentHead = getCebeca(state->snake);
    Coordinate newHead;

    newHead.x = (currentHead.x + state->dx + WIDTH) % WIDTH;
    newHead.y = (currentHead.y + state->dy + HEIGHT) % HEIGHT;

    Coordinate tail = {-1, -1};
    if (newHead.x != state->fruit.x || newHead.y != state->fruit.y)
    {
        tail = removeFim(state->snake);
        remover(state->board, tail);
    }

    int entityAtNewPos = getBoard(state->board, newHead);

    if (entityAtNewPos == ENTITY_SNAKE)
    {
        printf("\n\n GAME OVER! \n\n");
        SLEEP_MS(2000);
        state->running = FALSE;
        return;
    }

    insereInicio(state->snake, newHead);
    put(state->board, newHead, ENTITY_SNAKE);

    if (newHead.x == state->fruit.x && newHead.y == state->fruit.y)
    {
        state->score += 10;
        state->fruit = spawnFruit(state->board);
    }

    SLEEP_MS(state->speed);

    if (state->isDificult)
    {
        if (state->score % 50 == 0 && state->score > 0)
        {
            if (state->speed > 30)
                state->speed -= 1;
        }
    }
}

void menu(GameState *state)
{
    printf("Jogar em qual nivel: \n0-facil\n1-normal\n2-dificil\n");
    scanf("%d", &state->nivel);

    switch (state->nivel)
    {
    case 0:
        state->speed = 230;
        break;
    case 1:
        state->speed = 150;
        state->isDificult = TRUE;
        break;
    case 2:
        state->speed = 100;
        state->isDificult = TRUE;
        break;
    default:
        state->speed = 50;
        state->isDificult = TRUE;
        break;
    }
}

int main()
{
    srand(time(NULL));

    GameState state = {
        .snake = criarSnake(WIDTH / 2, HEIGHT / 2),
        .board = criarBoard(),
        .score = 0,
        .running = TRUE,
        .speed = 0,
        .nivel = 0,
        .isDificult = FALSE,
        .dx = 1,
        .dy = 0};

    put(state.board, getCebeca(state.snake), ENTITY_SNAKE);
    state.fruit = spawnFruit(state.board);

    menu(&state);

    while (state.running)
    {
        game(&state);
    }

    liberarSnake(state.snake);
    liberarBoard(state.board);
    return 0;
}
