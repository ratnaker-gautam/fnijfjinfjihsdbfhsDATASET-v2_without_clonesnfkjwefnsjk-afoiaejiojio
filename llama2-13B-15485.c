//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int mass;
} Object;

Object balls[10];

void updatePositions(void) {
    for (int i = 0; i < 10; i++) {
        Object* ball = &balls[i];
        ball->position.x += ball->mass * sin(ball->position.y * M_PI / 180);
        ball->position.y += ball->mass * cos(ball->position.x * M_PI / 180);
        ball->position.x += GRAVITY * ball->mass * ball->position.y / WORLD_SIZE;
        ball->position.y += GRAVITY * ball->mass * ball->position.x / WORLD_SIZE;
    }
}

void draw(void) {
    for (int i = 0; i < 10; i++) {
        Object* ball = &balls[i];
        printf("Ball %d: (%d, %d)\n", i, ball->position.x, ball->position.y);
    }
}

int main(void) {
    for (int i = 0; i < 10; i++) {
        Object* ball = &balls[i];
        ball->mass = rand() % 10 + 1;
        ball->position.x = rand() % WORLD_SIZE;
        ball->position.y = rand() % WORLD_SIZE;
    }

    while (1) {
        updatePositions();
        draw();
    }

    return 0;
}