//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 1
#define DELAY 100000

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void draw_vehicle(int x, int y, char color) {
    printf("\x1b[H");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("\x1b[38;5;%dm ", color);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(int *x, int *y, enum Direction direction) {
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

    enum Direction direction = UP;

    while (true) {
        system("clear");
        draw_vehicle(x, y, 1);

        int key = getchar();

        switch (key) {
            case 'w':
            case 'W':
                direction = UP;
                break;
            case's':
            case 'S':
                direction = DOWN;
                break;
            case 'a':
            case 'A':
                direction = LEFT;
                break;
            case 'd':
            case 'D':
                direction = RIGHT;
                break;
            case 27:
                exit(0);
        }

        move_vehicle(&x, &y, direction);

        usleep(DELAY);
    }

    return 0;
}