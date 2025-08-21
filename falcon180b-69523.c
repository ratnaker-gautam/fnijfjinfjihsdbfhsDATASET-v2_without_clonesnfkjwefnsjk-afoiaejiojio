//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 20
#define NUM_CARS 50
#define ROW_SIZE 8
#define COL_SIZE 10

typedef struct {
    int row;
    int col;
    int dir;
} Car;

void init_cars(Car cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % NUM_ROWS;
        cars[i].col = rand() % NUM_COLS;
        cars[i].dir = rand() % 2;
    }
}

void print_car(Car car) {
    if (car.dir == 0) {
        printf("-");
    } else {
        printf("\\");
    }
}

void print_road(int road[NUM_ROWS][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (road[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_cars(Car cars[], int road[NUM_ROWS][NUM_COLS]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        int new_row = cars[i].row + cars[i].dir;
        int new_col = cars[i].col;
        if (new_row >= 0 && new_row < NUM_ROWS && road[new_row][new_col] == 0) {
            cars[i].row = new_row;
        } else {
            cars[i].dir = -cars[i].dir;
        }
        cars[i].col += cars[i].dir;
    }
}

int main() {
    srand(time(NULL));
    Car cars[NUM_CARS];
    init_cars(cars);

    int road[NUM_ROWS][NUM_COLS] = {0};
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if ((i + j) % 2 == 0) {
                road[i][j] = 1;
            }
        }
    }

    while (1) {
        system("clear");
        print_road(road);
        printf("\n");
        for (i = 0; i < NUM_CARS; i++) {
            print_car(cars[i]);
        }
        printf("\n");
        move_cars(cars, road);
        usleep(100000);
    }

    return 0;
}