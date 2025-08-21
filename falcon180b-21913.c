//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 3
#define NUM_CARS 50
#define NUM_CYCLES 100

typedef struct {
    int road;
    int lane;
    int speed;
    int dir;
} Car;

void initCars(Car cars[]);
void printCar(Car car);
void moveCars(Car cars[], int numCars);

int main() {
    srand(time(NULL));

    Car cars[NUM_CARS];
    initCars(cars);

    for (int i = 0; i < NUM_CYCLES; i++) {
        printf("Cycle %d:\n", i + 1);
        for (int j = 0; j < NUM_CARS; j++) {
            printCar(cars[j]);
        }
        moveCars(cars, NUM_CARS);
        printf("\n");
    }

    return 0;
}

void initCars(Car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].road = rand() % NUM_ROADS;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % 11 + 5;
        cars[i].dir = rand() % 2 == 0? 1 : -1;
    }
}

void printCar(Car car) {
    printf("Car on road %d, lane %d, speed %d km/h, direction %s\n",
           car.road, car.lane, car.speed, car.dir == 1? "forward" : "reverse");
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        int road = cars[i].road;
        int lane = cars[i].lane;
        int speed = cars[i].speed;
        int dir = cars[i].dir;

        if (dir == 1) {
            lane++;
        } else {
            lane--;
        }

        if (lane < 0 || lane >= NUM_LANES) {
            dir = -dir;
            lane = (dir == 1)? 0 : NUM_LANES - 1;
        }

        speed += (dir == 1)? 1 : -1;
        if (speed < 1) {
            speed = 1;
        } else if (speed > 10) {
            speed = 10;
        }

        cars[i].lane = lane;
        cars[i].speed = speed;
    }
}