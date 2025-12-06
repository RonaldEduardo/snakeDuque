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

int dx = 1, dy = 0;

void movimentacao()
{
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
}

void game(Snake *snake, Board *board, Coordinate *fruit, int *score, int *running, int *speed)
{
    CLEAR_SCREEN;

    renderizar(board, snake, *score);

    movimentacao();

    Coordinate currentHead = getCebeca(snake);
    Coordinate newHead;

    newHead.x = (currentHead.x + dx + WIDTH) % WIDTH;
    newHead.y = (currentHead.y + dy + HEIGHT) % HEIGHT;

    Coordinate tail = {-1, -1};
    if (newHead.x != fruit->x || newHead.y != fruit->y)
    {
        tail = removeFim(snake);
        remover(board, tail);
    }

    int entityAtNewPos = getBoard(board, newHead);

    if (entityAtNewPos == ENTITY_SNAKE)
    {
        printf("\n\n GAME OVER! \n\n");
        SLEEP_MS(2000);
        *running = FALSE;
        return;
    }

    insereInicio(snake, newHead);
    put(board, newHead, ENTITY_SNAKE);

    if (newHead.x == fruit->x && newHead.y == fruit->y)
    {
        *score += 10;
        *fruit = spawnFruit(board);
    }

    SLEEP_MS(*speed);
}

int main()
{
    srand(time(NULL));

    Snake *snake = criarSnake(WIDTH / 2, HEIGHT / 2);
    Board *board = criarBoard();

    put(board, getCebeca(snake), ENTITY_SNAKE);

    Coordinate fruit = spawnFruit(board);

    int score = 0;
    int running = TRUE;
    int speed = 250;

    while (running)
    {
        game(snake, board, &fruit, &score, &running, &speed);
    }

    liberarSnake(snake);
    liberarBoard(board);
    return 0;
}
