//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 20
#define ROW_SIZE 30
#define COL_SIZE 30
#define DELAY 100

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct car {
    int x, y;
    enum direction dir;
};

void init_cars(struct car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % NUM_COLS;
        cars[i].y = rand() % NUM_ROWS;
        cars[i].dir = rand() % 4;
    }
}

void print_car(struct car car) {
    switch (car.dir) {
        case UP:
            printf("^");
            break;
        case DOWN:
            printf("v");
            break;
        case LEFT:
            printf("<");
            break;
        case RIGHT:
            printf(">");
            break;
    }
}

void move_car(struct car *car, enum direction dir) {
    int new_x = car->x;
    int new_y = car->y;

    switch (dir) {
        case UP:
            new_y--;
            break;
        case DOWN:
            new_y++;
            break;
        case LEFT:
            new_x--;
            break;
        case RIGHT:
            new_x++;
            break;
    }

    if (new_x >= 0 && new_x < NUM_COLS && new_y >= 0 && new_y < NUM_ROWS) {
        car->x = new_x;
        car->y = new_y;
    }
}

int main() {
    srand(time(NULL));

    struct car cars[NUM_CARS];
    init_cars(cars);

    while (1) {
        system("clear");

        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                printf(" ");
            }
            printf("\n");
        }

        for (int i = 0; i < NUM_CARS; i++) {
            print_car(cars[i]);
        }

        for (int i = 0; i < NUM_CARS; i++) {
            move_car(&cars[i], cars[i].dir);
        }

        usleep(DELAY * 1000);
    }

    return 0;
}