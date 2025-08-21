//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1
#define BALL 'O'
#define PADDLE '|'
#define EMPTY ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void clearScreen() {
    system("clear");
}

void drawGame(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    char screen[HEIGHT][WIDTH];
    memset(screen, EMPTY, sizeof(screen));

    screen[ball->y][ball->x] = BALL;

    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (playerPaddle->y + i < HEIGHT) {
            screen[playerPaddle->y + i][playerPaddle->x] = PADDLE;
        }
        if (aiPaddle->y + i < HEIGHT) {
            screen[aiPaddle->y + i][aiPaddle->x] = PADDLE;
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

void moveBall(Ball *ball, int *ballDirX, int *ballDirY) {
    ball->x += *ballDirX;
    ball->y += *ballDirY;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *ballDirY *= -1;
    }
}

void movePlayerPaddle(Paddle *paddle, char direction) {
    if (direction == 'w' && paddle->y > 0) {
        paddle->y--;
    } else if (direction == 's' && paddle->y < HEIGHT - PADDLE_HEIGHT) {
        paddle->y++;
    }
}

void moveAIPaddle(Paddle *aiPaddle, Ball *ball) {
    if (ball->y < aiPaddle->y && aiPaddle->y > 0) {
        aiPaddle->y--;
    } else if (ball->y > aiPaddle->y + PADDLE_HEIGHT - 1 && aiPaddle->y < HEIGHT - PADDLE_HEIGHT) {
        aiPaddle->y++;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle playerPaddle = {WIDTH - PADDLE_WIDTH, (HEIGHT - PADDLE_HEIGHT) / 2};
    Paddle aiPaddle = {0, (HEIGHT - PADDLE_HEIGHT) / 2};

    int ballDirX = (rand() % 2 == 0) ? 1 : -1;
    int ballDirY = (rand() % 2 == 0) ? 1 : -1;

    while (1) {
        clearScreen();
        drawGame(&ball, &playerPaddle, &aiPaddle);

        if (kbhit()) {
            char input = getchar();
            movePlayerPaddle(&playerPaddle, input);
        }

        moveBall(&ball, &ballDirX, &ballDirY);
        moveAIPaddle(&aiPaddle, &ball);

        usleep(50000); // Control speed of the game
    }

    return 0;
}