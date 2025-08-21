//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 1000

typedef struct {
    int x;
    int y;
    int speed;
} Car;

typedef struct {
    int length;
    int capacity;
    int cars;
} Road;

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    int num_roads = rand() % MAX_ROADS + 1;
    int num_cars = rand() % MAX_CARS + 1;

    for (int i = 0; i < num_roads; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].capacity = rand() % 100 + 1;
        roads[i].cars = 0;
    }

    for (int i = 0; i < num_cars; i++) {
        cars[i].x = rand() % num_roads;
        cars[i].y = 0;
        cars[i].speed = rand() % 10 + 1;
    }

    int time = 0;
    while (time < MAX_TIME) {
        for (int i = 0; i < num_cars; i++) {
            int road_index = cars[i].x;
            Road* road = &roads[road_index];

            if (road->cars < road->capacity) {
                road->cars++;
                cars[i].y++;
            } else {
                road->cars--;
                cars[i].y--;
            }
        }

        for (int i = 0; i < num_cars; i++) {
            int road_index = cars[i].x;
            Road* road = &roads[road_index];

            if (road->cars > 0) {
                cars[i].x = road_index;
            } else {
                cars[i].x = rand() % num_roads;
            }

            if (cars[i].y == road->length - 1) {
                road->cars--;
                cars[i].y = 0;
            } else {
                cars[i].y++;
            }
        }

        time++;
    }

    return 0;
}