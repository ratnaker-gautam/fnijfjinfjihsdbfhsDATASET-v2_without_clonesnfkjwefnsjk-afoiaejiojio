//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 10
#define DELAY 10000

void draw_car(int x, int y) {
    printf("\x1B[H");
    printf("\x1B[2J");
    printf("\x1B[%d;%dH", y, x);
    printf(" ___ ");
    printf("\x1B[1A");
    printf("\x1B[%d;%dH", y, x);
    printf("|   |");
    printf("\x1B[1B");
    printf("\x1B[%d;%dH", y, x);
    printf("|   |");
    printf("\x1B[1C");
    printf("\x1B[%d;%dH", y, x);
    printf("|   |");
    printf("\x1B[1D");
    printf("\x1B[%d;%dH", y, x);
    printf("|   |");
}

void move_car(int *x, int *y, int direction) {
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
    int direction = rand() % 4;

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == y && j == x) {
                    draw_car(j, i);
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        move_car(&x, &y, direction);
        usleep(DELAY);
    }

    return 0;
}