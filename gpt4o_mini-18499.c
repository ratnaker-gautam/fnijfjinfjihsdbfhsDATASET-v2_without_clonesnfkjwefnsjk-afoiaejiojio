//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 1
#define TOTAL_BRICKS 30

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    bool active;
} Brick;

void setup(Brick bricks[]) {
    int index = 0;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 5; j++) {
            bricks[index].x = j * BRICK_WIDTH + 1;
            bricks[index].y = i + 1;
            bricks[index].active = true;
            index++;
        }
    }
}

void initializeGame(Ball *ball, Paddle *paddle, Brick bricks[]) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT - 2;
    ball->dx = 1;
    ball->dy = -1;

    paddle->x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle->y = HEIGHT - 1;

    setup(bricks);
}

char getch() {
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

bool kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return true;
    }
    return false;
}

void clearScreen() {
    printf("\033[H\033[J");
}

void draw(Ball ball, Paddle paddle, Brick bricks[]) {
    clearScreen();

    for (int i = 0; i < WIDTH + 2; i++) putchar('#');
    putchar('\n');

    for (int y = 0; y < HEIGHT; y++) {
        putchar('#');
        for (int x = 0; x < WIDTH; x++) {
            if (ball.x == x && ball.y == y)
                putchar('O');
            else if (paddle.x <= x && x < paddle.x + PADDLE_WIDTH && paddle.y == y)
                putchar('=');
            else {
                bool printed = false;
                for (int j = 0; j < TOTAL_BRICKS; j++) {
                    if (bricks[j].active && bricks[j].x == x && bricks[j].y == y) {
                        putchar('*');
                        printed = true;
                        break;
                    }
                }
                if (!printed) putchar(' ');
            }
        }
        putchar('#');
        putchar('\n');
    }

    for (int i = 0; i < WIDTH + 2; i++) putchar('#');
    putchar('\n');
}

void updateBall(Ball *ball, Paddle paddle, Brick bricks[]) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x <= 0 || ball->x >= WIDTH - 1) ball->dx *= -1;
    if (ball->y <= 0) ball->dy *= -1;

    if (ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        ball->dy *= -1;
    } else if (ball->y == HEIGHT) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT - 2;
    }

    for (int i = 0; i < TOTAL_BRICKS; i++) {
        if (bricks[i].active && ball->x >= bricks[i].x && ball->x < bricks[i].x + BRICK_WIDTH && ball->y == bricks[i].y) {
            bricks[i].active = false;
            ball->dy *= -1;
        }
    }
}

int main() {
    Ball ball;
    Paddle paddle;
    Brick bricks[TOTAL_BRICKS];

    initializeGame(&ball, &paddle, bricks);

    while (true) {
        draw(ball, paddle, bricks);
        usleep(50000);

        if (kbhit()) {
            char key = getch();
            if (key == 'a' && paddle.x > 0) paddle.x--;
            if (key == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
            if (key == 'q') break;
        }

        updateBall(&ball, paddle, bricks);
    }

    return 0;
}