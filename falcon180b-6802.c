//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 2
#define DELAY 100000

void draw_vehicle(int x, int y) {
    printf("\x1b[H");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("\x1b[31m%c\x1b[0m", 219);
            } else if (i == y) {
                printf("\x1b[31m%c\x1b[0m", 196);
            } else if (j == x) {
                printf("\x1b[31m%c\x1b[0m", 217);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(int *x, int *y, int direction) {
    switch (direction) {
        case 0:
            (*y)--;
            break;
        case 1:
            (*x)++;
            break;
        case 2:
            (*y)++;
            break;
        case 3:
            (*x)--;
            break;
    }
}

int main() {
    srand(time(NULL));

    int x = 0, y = 0;
    int speed = SPEED;
    int delay = DELAY;

    printf("\x1b[2J");
    draw_vehicle(x, y);

    while (1) {
        int direction = rand() % 4;
        move_vehicle(&x, &y, direction);
        draw_vehicle(x, y);

        usleep(delay);
    }

    return 0;
}