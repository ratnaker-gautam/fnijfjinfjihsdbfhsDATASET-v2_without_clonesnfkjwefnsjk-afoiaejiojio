//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3
#define DELAY 100000

void draw_car(int x, int y) {
    printf("\033[H\033[2J");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("\033[31m@\033[0m");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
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
    srand(time(0));
    int car_x = rand() % WIDTH;
    int car_y = rand() % HEIGHT;

    while (1) {
        system("clear");
        draw_car(car_x, car_y);
        printf("\033[2;0H");
        int key;
        scanf("%d", &key);

        switch (key) {
            case 97:
                move_car(&car_x, &car_y, 0);
                break;
            case 100:
                move_car(&car_x, &car_y, 1);
                break;
            case 105:
                move_car(&car_x, &car_y, 2);
                break;
            case 108:
                move_car(&car_x, &car_y, 3);
                break;
            default:
                printf("Invalid key\n");
        }

        usleep(DELAY);
    }

    return 0;
}