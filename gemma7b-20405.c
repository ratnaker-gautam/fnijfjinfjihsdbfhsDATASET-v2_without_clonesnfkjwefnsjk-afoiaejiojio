//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALLS 5
#define BOARD_SIZE 10

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball balls[MAX_BALLS];

void initialize_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x = rand() % BOARD_SIZE;
        balls[i].y = rand() % BOARD_SIZE;
        balls[i].dx = (rand() % 2) - 1;
        balls[i].dy = (rand() % 2) - 1;
    }
}

void update_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x += balls[i].dx * 0.1;
        balls[i].y += balls[i].dy * 0.1;

        if (balls[i].x < 0 || balls[i].x >= BOARD_SIZE) {
            balls[i].dx *= -1;
        }

        if (balls[i].y < 0 || balls[i].y >= BOARD_SIZE) {
            balls[i].dy *= -1;
        }
    }
}

void draw_board() {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            int is_ball = 0;
            for (int i = 0; i < MAX_BALLS; i++) {
                if (balls[i].x == x && balls[i].y == y) {
                    is_ball = 1;
                }
            }

            if (is_ball) {
                printf("O ");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize_balls();

    while (1) {
        update_balls();
        draw_board();

        if (balls[0].x == balls[0].y) {
            printf("Game Over!\n");
            break;
        }

        sleep(0.1);
    }

    return 0;
}