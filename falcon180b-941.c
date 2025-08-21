//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define MAX_CARS 50
#define CAR_SPEED 1
#define TIME_GAP 200

int map[ROWS][COLS];
int car_count = 0;
int car_x, car_y;
int start_x, start_y;
int end_x, end_y;
int direction = 1;

void init_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = 0;
        }
    }
}

void draw_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (map[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_car() {
    if (direction == 1) {
        car_x++;
    } else {
        car_x--;
    }
    car_y += car_x;
    if (car_y >= ROWS - 1) {
        car_y = ROWS - 1;
        direction = -1;
    } else if (car_y <= 0) {
        car_y = 0;
        direction = 1;
    }
}

void generate_car() {
    int i;
    for (i = 0; i < 10; i++) {
        start_x = rand() % ROWS;
        start_y = rand() % COLS;
        if (map[start_x][start_y] == 0) {
            map[start_x][start_y] = 1;
            car_x = start_x;
            car_y = start_y;
            car_count++;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    init_map();
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        generate_car();
    }
    while (1) {
        system("clear");
        draw_map();
        printf("Cars: %d\n", car_count);
        usleep(TIME_GAP * 1000);
    }
    return 0;
}