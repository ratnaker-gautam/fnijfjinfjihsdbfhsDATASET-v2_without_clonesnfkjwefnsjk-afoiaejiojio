//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ROADS 10
#define MAX_CARS 100

typedef struct {
    int id;
    int speed;
    int direction;
    int road_index;
} Car;

typedef struct {
    int length;
    int capacity;
    int cars_count;
} Road;

int main() {
    srand(time(NULL));
    int roads_count = rand() % MAX_ROADS + 1;
    Road roads[roads_count];
    for (int i = 0; i < roads_count; i++) {
        roads[i].length = rand() % 1000 + 1;
        roads[i].capacity = rand() % 1000 + 1;
        roads[i].cars_count = 0;
    }
    int cars_count = rand() % MAX_CARS + 1;
    Car cars[cars_count];
    for (int i = 0; i < cars_count; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % 100 + 1;
        cars[i].direction = rand() % 2;
        cars[i].road_index = -1;
    }
    int total_cars_passed = 0;
    while (total_cars_passed < cars_count * 10) {
        for (int i = 0; i < cars_count; i++) {
            if (cars[i].road_index == -1) {
                int j;
                for (j = 0; j < roads_count; j++) {
                    if (roads[j].cars_count < roads[j].capacity) {
                        cars[i].road_index = j;
                        roads[j].cars_count++;
                        break;
                    }
                }
            }
            else {
                Road *road = &roads[cars[i].road_index];
                int distance_left = road->length - cars[i].speed;
                if (distance_left <= 0) {
                    cars[i].road_index = -1;
                    total_cars_passed++;
                }
                else {
                    road->cars_count--;
                    cars[i].speed = rand() % 100 + 1;
                    cars[i].direction = rand() % 2;
                    cars[i].road_index = -1;
                }
            }
        }
    }
    printf("Total cars passed: %d\n", total_cars_passed);
    return 0;
}