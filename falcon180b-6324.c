//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 20
#define NUM_CARS 50
#define SPEED_LIMIT 5

// Define the structure for each car
typedef struct {
    int row;
    int col;
    int speed;
    int direction;
} Car;

// Function to initialize the traffic
void init_traffic(Car traffic[][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            traffic[i][j].row = i;
            traffic[i][j].col = j;
            traffic[i][j].speed = 0;
            traffic[i][j].direction = 0;
        }
    }
}

// Function to move the cars
void move_cars(Car traffic[][NUM_COLS], int time) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (traffic[i][j].speed > 0) {
                traffic[i][j].col += traffic[i][j].direction;
                if (traffic[i][j].col >= NUM_COLS - 1) {
                    traffic[i][j].col = 0;
                } else if (traffic[i][j].col < 0) {
                    traffic[i][j].col = NUM_COLS - 1;
                }
            }
        }
    }
}

// Function to print the traffic
void print_traffic(Car traffic[][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (traffic[i][j].speed > 0) {
                printf(">");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Car traffic[NUM_ROWS][NUM_COLS];
    init_traffic(traffic);

    int time = 0;
    while (time < 100) {
        move_cars(traffic, time);
        print_traffic(traffic);
        time++;
        usleep(100000);
    }

    return 0;
}