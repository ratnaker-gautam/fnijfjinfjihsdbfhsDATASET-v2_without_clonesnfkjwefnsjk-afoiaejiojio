//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

int road[SIZE][SIZE];
int car_x, car_y, car_dir;
int car_speed = 1;

void init() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            road[i][j] = 0;
        }
    }
}

void draw_road() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (road[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void draw_car() {
    switch (car_dir) {
        case 0:
            printf("v");
            break;
        case 1:
            printf("^");
            break;
        case 2:
            printf("<");
            break;
        case 3:
            printf(">");
            break;
    }
}

void move_car() {
    int new_x = car_x + car_dir;
    int new_y = car_y;

    if (new_x >= 0 && new_x < SIZE && road[new_x][new_y] == 0) {
        car_x = new_x;
    }

    if (new_y >= 0 && new_y < SIZE && road[car_x][new_y] == 0) {
        car_y = new_y;
    }

    if (car_speed > 0) {
        car_speed--;
    }
}

int main() {
    srand(time(NULL));

    init();

    car_x = rand() % SIZE;
    car_y = rand() % SIZE;
    car_dir = rand() % 4;
    car_speed = rand() % 10 + 1;

    while (1) {
        system("clear");
        draw_road();
        draw_car();

        move_car();

        usleep(50000);
    }

    return 0;
}