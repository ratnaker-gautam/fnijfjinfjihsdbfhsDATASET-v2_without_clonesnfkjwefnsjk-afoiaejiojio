//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3
#define DELAY 100000

void draw_vehicle(int x, int y) {
    printf("\x1B[H\x1B[2J");
    printf("\x1B[0;0H");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x)
                printf("\x1B[1;31m#\x1B[0m");
            else
                printf(" ");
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
        default:
            break;
    }
    if (*x < 0) *x = WIDTH - 1;
    if (*x >= WIDTH) *x = 0;
    if (*y < 0) *y = HEIGHT - 1;
    if (*y >= HEIGHT) *y = 0;
}

int main() {
    srand(time(0));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int direction = rand() % 4;

    while (1) {
        draw_vehicle(x, y);
        move_vehicle(&x, &y, direction);
        usleep(DELAY);
    }

    return 0;
}