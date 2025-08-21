//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50
#define NUM_CARS 100
#define SPEED_LIMIT 10

// Car struct to hold car information
typedef struct {
    int row;
    int col;
    int speed;
    int dir;
} Car;

// Function prototypes
void init_cars(Car cars[]);
void print_car(Car car);
int move_car(Car car);

int main() {
    Car cars[NUM_CARS];
    init_cars(cars);
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i % 10 == 0 && j % 10 == 0) {
                printf("+---");
            } else if (i % 10 == 0) {
                printf("+--");
            } else if (j % 10 == 0) {
                printf("+");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    int count = 0;
    while (count < NUM_CARS) {
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (cars[count].row == i && cars[count].col == j) {
                    printf("C");
                }
            }
        }
        count++;
    }
    return 0;
}

// Initialize cars with random speed and direction
void init_cars(Car cars[]) {
    srand(time(NULL));
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % ROWS;
        cars[i].col = rand() % COLS;
        cars[i].speed = rand() % SPEED_LIMIT + 1;
        cars[i].dir = rand() % 2;
    }
}

// Print car in ASCII format
void print_car(Car car) {
    if (car.dir == 0) {
        printf(">");
    } else {
        printf("<");
    }
}

// Move car based on speed and direction
int move_car(Car car) {
    if (car.dir == 0) {
        car.col++;
    } else {
        car.col--;
    }
    if (car.col < 0 || car.col >= COLS) {
        car.dir =!car.dir;
    }
    return car.speed;
}