//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_LANES 4
#define NUM_CARS 50
#define NUM_ITERATIONS 100
#define DELAY 200000

typedef struct {
    int position;
    int speed;
} Car;

void initialize(Car cars[]) {
    int i;
    for(i=0; i<NUM_CARS; i++) {
        cars[i].position = 0;
        cars[i].speed = rand() % 100 + 1;
    }
}

void update_position(Car cars[], int road_index, int lane_index, int speed) {
    int i;
    for(i=0; i<NUM_CARS; i++) {
        if(cars[i].position == road_index && cars[i].speed == speed) {
            if(lane_index > cars[i].speed) {
                printf("Car %d is changing lanes from %d to %d\n", i, cars[i].position, lane_index);
                cars[i].position = lane_index;
            }
        }
    }
}

void main() {
    int i, j, k;
    Car cars[NUM_CARS];
    initialize(cars);

    for(i=0; i<NUM_ITERATIONS; i++) {
        for(j=0; j<NUM_ROADS; j++) {
            for(k=0; k<NUM_LANES; k++) {
                update_position(cars, j, k, k*10);
            }
        }
        printf("\n");
        sleep(DELAY);
    }
}