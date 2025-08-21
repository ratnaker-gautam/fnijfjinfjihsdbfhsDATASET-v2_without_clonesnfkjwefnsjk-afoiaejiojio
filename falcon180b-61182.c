//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_CARS 50

int map[MAX_ROWS][MAX_COLS];
int car_x[MAX_CARS], car_y[MAX_CARS];
int car_dir[MAX_CARS];
int car_speed[MAX_CARS];
int num_cars;

void init_map() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            map[i][j] = 0;
        }
    }
}

void init_cars() {
    srand(time(NULL));
    for (int i = 0; i < MAX_CARS; i++) {
        car_x[i] = rand() % MAX_ROWS;
        car_y[i] = rand() % MAX_COLS;
        car_dir[i] = rand() % 4;
        car_speed[i] = rand() % 4 + 1;
    }
    num_cars = MAX_CARS;
}

void print_map() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (map[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_cars() {
    for (int i = 0; i < num_cars; i++) {
        int nx = car_x[i] + car_dir[i];
        int ny = car_y[i] + (car_dir[i] - 1);
        if (nx >= 0 && nx < MAX_ROWS && ny >= 0 && ny < MAX_COLS && map[nx][ny] == 0) {
            car_x[i] = nx;
            car_y[i] = ny;
        } else {
            car_dir[i] = (car_dir[i] + 1) % 4;
        }
        car_x[i] += car_dir[i];
        car_y[i] += (car_dir[i] - 1);
    }
}

int main() {
    init_map();
    init_cars();

    while (1) {
        system("clear");
        print_map();
        move_cars();
        printf("\nPress any key to continue...\n");
        getchar();
    }

    return 0;
}