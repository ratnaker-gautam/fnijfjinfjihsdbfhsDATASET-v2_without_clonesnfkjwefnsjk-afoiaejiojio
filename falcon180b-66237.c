//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 1

enum direction {
    UP = 0,
    DOWN,
    LEFT,
    RIGHT
};

void draw_vehicle(int x, int y, char color) {
    printf("\e[H\e[2J");
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == y && j == x) {
                printf("\e[1;%dm \e[0m", color);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(int *x, int *y, enum direction dir) {
    switch (dir) {
        case UP:
            --(*y);
            break;
        case DOWN:
            ++(*y);
            break;
        case LEFT:
            --(*x);
            break;
        case RIGHT:
            ++(*x);
            break;
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    enum direction dir = rand() % 4;

    while (1) {
        system("clear");
        draw_vehicle(x, y, 32);
        move_vehicle(&x, &y, dir);
        usleep(1000000 / SPEED);
    }

    return 0;
}