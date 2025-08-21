//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define CAR_WIDTH 5
#define CAR_HEIGHT 2
#define SPEED 2
#define DELAY 100000

void draw_car(int x, int y) {
    printf("\033[H\033[2J");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x)
                printf("\033[41;37m  \033[0m");
            else
                printf(" ");
        }
        printf("\n");
    }
}

void move_car(int *x, int *y, int direction) {
    if (direction == 1) {
        if (*x + CAR_WIDTH < WIDTH - 1) {
            (*x)++;
        }
    } else if (direction == 2) {
        if (*y + CAR_HEIGHT < HEIGHT - 1) {
            (*y)++;
        }
    } else if (direction == 3) {
        if (*x > 0) {
            (*x)--;
        }
    } else if (direction == 4) {
        if (*y > 0) {
            (*y)--;
        }
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int direction = rand() % 4;

    while (1) {
        system("clear");
        draw_car(x, y);
        move_car(&x, &y, direction);

        printf("\033[2;0H");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == y && j == x)
                    printf("\033[41;37m  \033[0m");
                else
                    printf(" ");
            }
            printf("\n");
        }

        usleep(DELAY);
    }

    return 0;
}