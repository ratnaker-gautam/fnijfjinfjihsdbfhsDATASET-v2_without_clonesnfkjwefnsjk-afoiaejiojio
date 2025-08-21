//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 10
#define DELAY 100000

enum shape {
    CIRCLE,
    SQUARE,
    TRIANGLE
};

void draw_shape(enum shape shape, int x, int y) {
    switch (shape) {
        case CIRCLE:
            printf("O");
            break;
        case SQUARE:
            printf("#");
            break;
        case TRIANGLE:
            printf("^");
            break;
    }
}

void move_shape(enum shape shape, int *x, int *y, int direction) {
    switch (shape) {
        case CIRCLE:
            (*x) += direction;
            break;
        case SQUARE:
            (*x) += direction;
            break;
        case TRIANGLE:
            (*x) += direction;
            break;
    }
}

int main() {
    srand(time(NULL));
    int shape = rand() % 3;
    int x = 0, y = 0;

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                draw_shape(shape, j, i);
            }
        }
        printf("\n");

        int direction = rand() % 2 == 0? 1 : -1;
        move_shape(shape, &x, &y, direction);

        if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
            shape = rand() % 3;
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }

        usleep(DELAY);
    }

    return 0;
}