//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALLS 5
#define MAP_SIZE 20

typedef struct Ball {
    int x, y;
    int speed_x, speed_y;
} Ball;

Ball balls[MAX_BALLS];

void initialize_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x = rand() % MAP_SIZE;
        balls[i].y = rand() % MAP_SIZE;
        balls[i].speed_x = (rand() % 2) - 1;
        balls[i].speed_y = (rand() % 2) - 1;
    }
}

void update_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x += balls[i].speed_x * 0.05;
        balls[i].y += balls[i].speed_y * 0.05;

        if (balls[i].x < 0 || balls[i].x >= MAP_SIZE) {
            balls[i].speed_x *= -1;
        }

        if (balls[i].y < 0 || balls[i].y >= MAP_SIZE) {
            balls[i].speed_y *= -1;
        }
    }
}

void draw_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        printf("o ");
    }
    printf("\n");
}

int main() {
    initialize_balls();

    while (1) {
        update_balls();
        draw_balls();

        if (balls[0].x == balls[1].x && balls[0].y == balls[1].y) {
            printf("Game Over!");
            break;
        }

        sleep(0.1);
    }

    return 0;
}