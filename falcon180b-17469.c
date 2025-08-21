//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 50
#define ROW_SIZE 40
#define COL_SIZE 40
#define CAR_SIZE 20
#define DELAY 100

typedef struct {
    int row;
    int col;
    int dir;
    int speed;
} Car;

void init(Car cars[]);
void draw(Car cars[]);
void move(Car cars[]);

int main() {
    Car cars[NUM_CARS];
    init(cars);

    while (1) {
        system("clear");
        draw(cars);
        move(cars);
        usleep(DELAY * 1000);
    }

    return 0;
}

void init(Car cars[]) {
    int i;
    srand(time(NULL));

    for (i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % NUM_ROWS;
        cars[i].col = rand() % NUM_COLS;
        cars[i].dir = rand() % 4;
        cars[i].speed = rand() % 5 + 1;
    }
}

void draw(Car cars[]) {
    int i;

    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].dir == 0) {
            printf("\033[31m%c\033[0m", 219);
        } else if (cars[i].dir == 1) {
            printf("\033[31m%c\033[0m", 217);
        } else if (cars[i].dir == 2) {
            printf("\033[31m%c\033[0m", 216);
        } else if (cars[i].dir == 3) {
            printf("\033[31m%c\033[0m", 218);
        }
    }
}

void move(Car cars[]) {
    int i;

    for (i = 0; i < NUM_CARS; i++) {
        cars[i].row += cars[i].dir;
        cars[i].col += cars[i].speed;

        if (cars[i].row < 0) {
            cars[i].row = NUM_ROWS - 1;
        } else if (cars[i].row >= NUM_ROWS) {
            cars[i].row = 0;
        }

        if (cars[i].col < 0) {
            cars[i].col = NUM_COLS - 1;
        } else if (cars[i].col >= NUM_COLS) {
            cars[i].col = 0;
        }
    }
}