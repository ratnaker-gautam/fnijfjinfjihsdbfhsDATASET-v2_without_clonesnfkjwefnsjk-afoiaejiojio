//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 20
#define NUM_CARS 50
#define MAX_SPEED 5
#define MIN_SPEED 1
#define ROW_SIZE 40
#define COL_SIZE 20
#define CAR_SIZE 5

int row, col;
int speed;
int direction;
int num_cars;

void init_car(int car_num) {
    row = rand() % NUM_ROWS;
    col = rand() % NUM_COLS;
    speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    direction = rand() % 2;
}

void draw_car(int car_num) {
    int i, j;
    for (i = 0; i < CAR_SIZE; i++) {
        for (j = 0; j < CAR_SIZE; j++) {
            if ((i + row) >= 0 && (i + row) < NUM_ROWS &&
                (j + col) >= 0 && (j + col) < NUM_COLS) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_car(int car_num) {
    if (direction) {
        row--;
    } else {
        row++;
    }
    if (row >= NUM_ROWS) {
        direction = 0;
        row = NUM_ROWS - 1;
    } else if (row < 0) {
        direction = 1;
        row = 0;
    }
    col += speed;
    if (col >= NUM_COLS) {
        col = 0;
    }
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        init_car(i);
    }
    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        printf("Press any key to exit...\n");
        int choice;
        scanf("%d", &choice);
        if (choice == 27) {
            break;
        }
        for (i = 0; i < NUM_CARS; i++) {
            draw_car(i);
            move_car(i);
        }
        usleep(100000);
    }
    return 0;
}