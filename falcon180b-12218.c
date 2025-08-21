//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_LANES 3
#define NUM_CARS 100
#define MAX_SPEED 50
#define MIN_SPEED 10
#define RED_LIGHT_TIME 30
#define GREEN_LIGHT_TIME 60

typedef struct {
    int road_id;
    int lane_id;
    int speed;
    int direction;
} Car;

Car cars[NUM_CARS];
int current_time = 0;
int green_light_time = GREEN_LIGHT_TIME;
int red_light_time = RED_LIGHT_TIME;

void init_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].road_id = rand() % NUM_ROADS;
        cars[i].lane_id = rand() % NUM_LANES;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        cars[i].direction = rand() % 2;
    }
}

void print_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d: Road %d, Lane %d, Speed %d, Direction %d\n", i, cars[i].road_id, cars[i].lane_id, cars[i].speed, cars[i].direction);
    }
}

void move_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].direction == 0) {
            cars[i].speed -= 1;
            if (cars[i].speed < MIN_SPEED) {
                cars[i].speed = MIN_SPEED;
            }
        } else {
            cars[i].speed += 1;
            if (cars[i].speed > MAX_SPEED) {
                cars[i].speed = MAX_SPEED;
            }
        }
        cars[i].direction =!cars[i].direction;
    }
}

void change_lights() {
    if (green_light_time > 0) {
        green_light_time--;
    } else {
        green_light_time = GREEN_LIGHT_TIME;
        red_light_time = RED_LIGHT_TIME;
    }
}

int main() {
    srand(time(NULL));
    init_cars();

    while (1) {
        system("clear");
        printf("Current time: %d\n", current_time);
        print_cars();
        change_lights();
        move_cars();
        current_time++;
        sleep(1);
    }

    return 0;
}