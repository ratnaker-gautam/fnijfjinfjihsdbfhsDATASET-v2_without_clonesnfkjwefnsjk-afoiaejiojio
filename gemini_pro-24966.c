//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int dx, dy;
} Ball;

typedef struct {
    Position pos;
} Paddle;

void init(Ball *ball, Paddle *paddle) {
    ball->pos.x = WIDTH / 2;
    ball->pos.y = HEIGHT / 2;
    ball->dx = 1;
    ball->dy = 1;

    paddle->pos.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->pos.y = HEIGHT - 1;
}

void update(Ball *ball, Paddle *paddle) {
    ball->pos.x += ball->dx;
    ball->pos.y += ball->dy;

    if (ball->pos.x <= 0 || ball->pos.x >= WIDTH) {
        ball->dx = -ball->dx;
    }
    if (ball->pos.y <= 0) {
        ball->dy = -ball->dy;
    }
    if (ball->pos.y >= HEIGHT) {
        init(ball, paddle);
    }

    if (ball->pos.x >= paddle->pos.x && ball->pos.x <= paddle->pos.x + PADDLE_WIDTH && ball->pos.y == paddle->pos.y - 1) {
        ball->dy = -ball->dy;
    }
}

void draw(Ball *ball, Paddle *paddle) {
    system("clear");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball->pos.y && j == ball->pos.x) {
                printf("O");
            } else if (i == paddle->pos.y && j >= paddle->pos.x && j < paddle->pos.x + PADDLE_WIDTH) {
                printf("-");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Ball ball;
    Paddle paddle;
    init(&ball, &paddle);

    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    while (1) {
        char c = getchar();
        if (c == 'a' && paddle.pos.x > 0) {
            paddle.pos.x--;
        } else if (c == 'd' && paddle.pos.x + PADDLE_WIDTH < WIDTH) {
            paddle.pos.x++;
        } else if (c == 'q') {
            break;
        }

        update(&ball, &paddle);
        draw(&ball, &paddle);
        usleep(100000);
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return 0;
}