//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define ROAD_CAPACITY 100

int road[ROWS][COLS];
int cars[ROWS][COLS];
int num_cars;
int num_intersections;

void init_road() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            road[i][j] = ROAD_CAPACITY;
        }
    }
}

void init_cars() {
    srand(time(NULL));
    num_cars = rand() % 50 + 1;
    for (int i = 0; i < num_cars; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        while (road[row][col] >= ROAD_CAPACITY - 1) {
            row = rand() % ROWS;
            col = rand() % COLS;
        }
        cars[row][col] = 1;
    }
}

void print_road() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (road[i][j] >= ROAD_CAPACITY - 1) {
                printf("X");
            } else {
                printf("%d", road[i][j]);
            }
        }
        printf("\n");
    }
}

void move_cars() {
    for (int i = 0; i < num_cars; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        while (road[row][col] >= ROAD_CAPACITY - 1) {
            row = rand() % ROWS;
            col = rand() % COLS;
        }
        cars[row][col] = 1;
    }
}

int main() {
    init_road();
    init_cars();
    int time = 0;
    while (time < 100) {
        print_road();
        move_cars();
        time++;
        if (time % 10 == 0) {
            system("clear");
        }
    }
    return 0;
}