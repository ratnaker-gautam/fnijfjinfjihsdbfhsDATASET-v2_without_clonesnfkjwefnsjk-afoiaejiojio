//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define TIME_INTERVAL 1000 // time interval in milliseconds

typedef struct {
    int id;
    int road_id;
    int speed;
    int direction;
    int position;
} Car;

typedef struct {
    int id;
    int length;
    int capacity;
    int cars_passed;
} Road;

int main() {
    srand(time(NULL));

    // Initialize roads
    Road roads[MAX_ROADS];
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].length = rand() % 1000 + 1;
        roads[i].capacity = roads[i].length * 2;
        roads[i].cars_passed = 0;
    }

    // Initialize cars
    Car cars[MAX_CARS];
    int num_cars = rand() % 100 + 1;
    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].road_id = rand() % MAX_ROADS;
        cars[i].speed = rand() % 101;
        cars[i].direction = rand() % 2;
        cars[i].position = 0;
    }

    // Simulate traffic flow
    while (1) {
        for (int i = 0; i < MAX_ROADS; i++) {
            roads[i].cars_passed = 0;
        }

        for (int i = 0; i < MAX_CARS; i++) {
            if (cars[i].direction == 0) { // moving forward
                cars[i].position += cars[i].speed;
                if (cars[i].position >= roads[cars[i].road_id].length) {
                    cars[i].position = 0;
                    roads[cars[i].road_id].cars_passed++;
                }
            } else { // moving backward
                cars[i].position -= cars[i].speed;
                if (cars[i].position <= 0) {
                    cars[i].position = roads[cars[i].road_id].length - 1;
                    roads[cars[i].road_id].cars_passed++;
                }
            }
        }

        printf("Cars passed on each road:\n");
        for (int i = 0; i < MAX_ROADS; i++) {
            printf("%d: %d\n", i, roads[i].cars_passed);
        }

        usleep(TIME_INTERVAL * 1000);
    }

    return 0;
}