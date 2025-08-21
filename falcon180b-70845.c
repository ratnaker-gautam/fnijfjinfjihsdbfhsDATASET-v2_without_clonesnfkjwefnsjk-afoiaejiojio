//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5
#define DELAY 100000

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void draw_vehicle(int x, int y) {
    printf(" %c ", 219);
    printf(" %c ", 196);
    printf(" %c ", 196);
    printf(" %c ", 196);
}

void move_vehicle(int *x, int *y, enum direction direction) {
    switch (direction) {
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
    enum direction direction = UP;

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == y && j == x) {
                    draw_vehicle(j, i);
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        move_vehicle(&x, &y, direction);
        usleep(DELAY);
    }

    return 0;
}