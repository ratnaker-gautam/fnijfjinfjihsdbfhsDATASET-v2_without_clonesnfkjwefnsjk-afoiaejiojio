//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_random_direction(int* x, int* y) {
    srand(time(0));
    *x = rand() % 4 - 2;
    *y = rand() % 4 - 2;
}

void move_player(int x, int y, int x_paddle, int y_paddle, int width, int height) {
    if (x + 1 < width) {
        x = x + 1;
    } else if (x - 1 > 0) {
        x = x - 1;
    }

    if (y + 1 < height) {
        y = y + 1;
    } else if (y - 1 > 0) {
        y = y - 1;
    }
}

int main(void) {
    int x_paddle = 50;
    int y_paddle = 50;
    int x = 50;
    int y = 50;
    int width = 100;
    int height = 100;

    int direction[2] = {0, 0};
    generate_random_direction(&direction[0], &direction[1]);

    printf("Paddle: (%d, %d)\n", x_paddle, y_paddle);
    printf("Ball: (%d, %d)\n", x, y);

    while (x < width - 10 || x > width + 10 || y < height - 10 || y > height + 10) {
        printf("Ball: (%d, %d)\n", x, y);
        if (x < width - 10) {
            x = x + direction[0];
        } else if (x > width + 10) {
            x = x - direction[0];
        }

        if (y < height - 10) {
            y = y + direction[1];
        } else if (y > height + 10) {
            y = y - direction[1];
        }

        move_player(x, y, x_paddle, y_paddle, width, height);
    }

    return 0;
}