//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_MARGIN 5
#define BOUNCY 0.8
#define SPEED_UP 2.5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int velocityX;
    int velocityY;
} Ball;

Ball balls[5];

void initBalls() {
    int i;
    for (i = 0; i < 5; i++) {
        balls[i].pos.x = rand() % (100 - WALL_MARGIN) + WALL_MARGIN;
        balls[i].pos.y = rand() % (100 - WALL_MARGIN) + WALL_MARGIN;
        balls[i].velocityX = (rand() % 2) - 1;
        balls[i].velocityY = (rand() % 2) - 1;
    }
}

void updateBalls() {
    int i;
    for (i = 0; i < 5; i++) {
        balls[i].pos.x += balls[i].velocityX;
        balls[i].pos.y += balls[i].velocityY;
        if (balls[i].pos.x < WALL_MARGIN) {
            balls[i].velocityX = -balls[i].velocityX;
        } else if (balls[i].pos.x + balls[i].velocityX > 100 - WALL_MARGIN) {
            balls[i].velocityX = -balls[i].velocityX;
        }
        if (balls[i].pos.y < WALL_MARGIN) {
            balls[i].velocityY = -balls[i].velocityY;
        } else if (balls[i].pos.y + balls[i].velocityY > 100 - WALL_MARGIN) {
            balls[i].velocityY = -balls[i].velocityY;
        }
        if (balls[i].velocityX == 0 && balls[i].velocityY == 0) {
            balls[i].velocityX = (rand() % 2) - 1;
            balls[i].velocityY = (rand() % 2) - 1;
        }
    }
}

void drawBalls() {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%d, %d\n", balls[i].pos.x, balls[i].pos.y);
    }
}

int main() {
    initBalls();
    updateBalls();
    drawBalls();
    return 0;
}