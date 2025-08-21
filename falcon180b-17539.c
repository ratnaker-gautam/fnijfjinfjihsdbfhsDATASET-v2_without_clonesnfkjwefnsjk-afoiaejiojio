//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 10
#define COLS 10
#define CAR_SIZE 5
#define MAX_CARS 50

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct car {
    int row;
    int col;
    enum direction dir;
};

void init_cars(struct car cars[], int num_cars) {
    int i;
    for (i = 0; i < num_cars; i++) {
        cars[i].row = rand() % ROWS;
        cars[i].col = rand() % COLS;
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

void move_car(struct car *car, int speed) {
    switch (car->dir) {
        case UP:
            car->row--;
            break;
        case DOWN:
            car->row++;
            break;
        case LEFT:
            car->col--;
            break;
        case RIGHT:
            car->col++;
            break;
    }
    if (car->row < 0 || car->row >= ROWS || car->col < 0 || car->col >= COLS) {
        car->dir = (car->dir + 1) % 4;
    }
}

int main() {
    srand(time(NULL));
    struct car cars[MAX_CARS];
    int num_cars = rand() % MAX_CARS + 1;
    init_cars(cars, num_cars);
    int i, j;
    while (1) {
        system("clear");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf(" ");
            }
            printf("\n");
        }
        for (i = 0; i < num_cars; i++) {
            print_car(cars[i]);
        }
        for (i = 0; i < num_cars; i++) {
            move_car(&cars[i], 1);
        }
        usleep(100000);
    }
    return 0;
}