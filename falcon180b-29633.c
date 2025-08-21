//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 5

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void draw_car(int x, int y) {
    printf("\x1B[1;1H");
    for (int i = 0; i < WIDTH; i++) {
        printf(" ");
    }
    printf("\x1B[1;%dH", y);
    printf("  ");
    printf("\x1B[1;%dH", y + 1);
    printf("--+--");
    printf("\x1B[1;%dH", y + 2);
    printf("|   |");
    printf("\x1B[1;%dH", y + 3);
    printf("\\__/");
}

void move_car(int *x, int *y, enum direction dir) {
    switch (dir) {
        case UP:
            (*y)--;
            break;
        case DOWN:
            (*y)++;
            break;
        case LEFT:
            (*x)--;
            break;
        case RIGHT:
            (*x)++;
            break;
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    enum direction dir = UP;

    while (1) {
        draw_car(x, y);
        move_car(&x, &y, dir);

        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            dir = (enum direction) rand() % 4;
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }

        usleep(1000000 / SPEED);
    }

    return 0;
}