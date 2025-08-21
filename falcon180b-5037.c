//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MIN_SPEED 10
#define MAX_SPEED 100
#define RED_LIGHT_TIME 10
#define GREEN_LIGHT_TIME 30

typedef struct {
    int id;
    int location;
    int speed;
    int direction;
    int waiting_time;
} Car;

typedef struct {
    int id;
    int length;
    int green_light_time;
    int red_light_time;
} Road;

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    int num_roads = 0;
    int num_cars = 0;

    for (int i = 0; i < MAX_ROADS; i++) {
        if (rand() % 2 == 0) {
            roads[i].id = i;
            roads[i].length = rand() % 100 + 1;
            roads[i].green_light_time = GREEN_LIGHT_TIME;
            roads[i].red_light_time = RED_LIGHT_TIME;
            num_roads++;
        }
    }

    for (int i = 0; i < MAX_CARS; i++) {
        if (rand() % 2 == 0) {
            cars[i].id = i;
            cars[i].location = -1;
            cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
            cars[i].direction = rand() % 2;
            cars[i].waiting_time = 0;
            num_cars++;
        }
    }

    printf("Number of roads: %d\n", num_roads);
    printf("Number of cars: %d\n", num_cars);

    while (1) {
        for (int i = 0; i < num_roads; i++) {
            if (roads[i].green_light_time > 0) {
                roads[i].green_light_time--;
            } else if (roads[i].red_light_time > 0) {
                roads[i].red_light_time--;
            } else {
                roads[i].green_light_time = GREEN_LIGHT_TIME;
                roads[i].red_light_time = RED_LIGHT_TIME;
            }
        }

        for (int i = 0; i < num_cars; i++) {
            if (cars[i].location >= 0 && cars[i].location < num_roads) {
                if (roads[cars[i].location].green_light_time > 0) {
                    cars[i].location++;
                    cars[i].waiting_time = 0;
                } else {
                    cars[i].waiting_time++;
                }
            } else {
                int road_id = rand() % num_roads;
                if (roads[road_id].green_light_time > 0) {
                    cars[i].location = road_id;
                    cars[i].waiting_time = 0;
                } else {
                    cars[i].waiting_time++;
                }
            }

            if (cars[i].waiting_time > 10) {
                cars[i].location = -1;
            }
        }
    }

    return 0;
}