//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BALL_RADIUS 1
#define GRAVITY 0.01
#define FPS 60

typedef struct {
    int x, y;
    double vx, vy;
} Ball;

void updateBall(Ball *ball);
void handleCollisions(Ball *ball);
void printBoard();

Ball ball;

int main() {
    srand(time(NULL));

    ball.x = WIDTH / 2;
    ball.y = HEIGHT - BALL_RADIUS * 2;
    ball.vx = rand() % 10 + 5;
    ball.vy = -GRAVITY;

    while (1) {
        updateBall(&ball);
        handleCollisions(&ball);
        system("clear"); // For Unix-based systems
        // or system("cls"); // For Windows
        printBoard();
        usleep(1000000 / FPS);
    }

    return 0;
}

void updateBall(Ball *ball) {
    ball->vy += GRAVITY;
    ball->x += ball->vx;
    ball->y += ball->vy;
}

void handleCollisions(Ball *ball) {
    if (ball->y > HEIGHT) {
        ball->vy = -fabs(ball->vy) * 0.5;
        ball->y = HEIGHT;
    }

    for (int i = 0; i < WIDTH; i++) {
        if (ball->x < i + BALL_RADIUS && ball->x + BALL_RADIUS > i &&
            ball->y < HEIGHT && ball->y + BALL_RADIUS > HEIGHT - 1) {
            ball->vx = -fabs(ball->vx);
            break;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (ball.x == j && ball.y == i)
                printf("O");
            else
                printf(".");
        }
        printf("\n");
    }
}