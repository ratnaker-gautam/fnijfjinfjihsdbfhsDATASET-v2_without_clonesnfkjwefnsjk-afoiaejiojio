//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.1
#define BOUNCY 0.5

typedef struct {
    int x;
    int y;
} Ball;

void update_balls(Ball *balls, int num_balls) {
    for (int i = 0; i < num_balls; i++) {
        Ball *ball = &balls[i];
        ball->y += GRAVITY;
        if (ball->y > WALL_THICKNESS) {
            ball->y = WALL_THICKNESS;
            ball->x += rand() % 2 * WALL_THICKNESS / 10;
        }
        if (ball->x < 0 || ball->x + WALL_THICKNESS > 800) {
            ball->x = rand() % 800 - WALL_THICKNESS;
        }
        if (ball->y < ball->x) {
            ball->y += BOUNCY * (ball->x - ball->y);
        }
    }
}

void draw_balls(Ball *balls, int num_balls) {
    for (int i = 0; i < num_balls; i++) {
        Ball *ball = &balls[i];
        printf("[%d] %d,", i, ball->x);
        if (ball->y < WALL_THICKNESS) {
            printf(" ^ ");
        } else {
            printf(" %d", ball->y);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Ball balls[100];
    int num_balls = 100;
    for (int i = 0; i < num_balls; i++) {
        balls[i].x = rand() % 800 - WALL_THICKNESS;
        balls[i].y = WALL_THICKNESS;
    }

    update_balls(balls, num_balls);
    draw_balls(balls, num_balls);

    return 0;
}