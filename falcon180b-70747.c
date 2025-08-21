//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 2
#define NUM_CARS 100
#define MAX_WAIT_TIME 10
#define MAX_SPEED 5
#define MIN_SPEED 1
#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 20
#define YELLOW_LIGHT_DURATION 5

typedef struct {
    int id;
    int road;
    int lane;
    int speed;
    int wait_time;
    int red_light_duration;
    int green_light_duration;
    int yellow_light_duration;
} Car;

void init_cars(Car* cars) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].wait_time = rand() % MAX_WAIT_TIME;
        cars[i].red_light_duration = RED_LIGHT_DURATION;
        cars[i].green_light_duration = GREEN_LIGHT_DURATION;
        cars[i].yellow_light_duration = YELLOW_LIGHT_DURATION;
    }
}

void print_cars(Car* cars) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d: Road %d, Lane %d, Speed %d, Wait Time %d\n", cars[i].id, cars[i].road, cars[i].lane, cars[i].speed, cars[i].wait_time);
    }
}

int main() {
    srand(time(NULL));
    Car cars[NUM_CARS];
    init_cars(cars);
    print_cars(cars);

    int i;
    for (i = 0; i < NUM_CARS; i++) {
        int road = cars[i].road;
        int lane = cars[i].lane;
        int speed = cars[i].speed;
        int wait_time = cars[i].wait_time;

        while (wait_time-- > 0) {
            printf("Car %d waiting at red light on road %d, lane %d\n", i, road, lane);
            fflush(stdout);
            usleep(100000);
        }

        printf("Car %d moving on road %d, lane %d with speed %d\n", i, road, lane, speed);
        fflush(stdout);
        usleep(speed * 100000);
    }

    return 0;
}