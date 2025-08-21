//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_DELAY 10
#define DELAY_STEP 0.1

typedef struct {
    int road_id;
    int speed;
    int delay;
} Car;

int roads[MAX_ROADS];
Car cars[MAX_CARS];

void init_roads() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = rand() % MAX_ROADS;
    }
}

void init_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].road_id = rand() % MAX_ROADS;
        cars[i].speed = rand() % 101;
        cars[i].delay = rand() % MAX_DELAY;
    }
}

void move_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        int road_id = cars[i].road_id;
        int speed = cars[i].speed;
        int delay = cars[i].delay;

        if (speed > 0) {
            if (delay > 0) {
                delay--;
            } else {
                int new_road_id = roads[road_id];
                while (new_road_id == road_id) {
                    new_road_id = roads[road_id];
                }
                road_id = new_road_id;
            }
        } else {
            if (delay < MAX_DELAY) {
                delay++;
            } else {
                speed = rand() % 101;
                delay = rand() % MAX_DELAY;
            }
        }

        cars[i].road_id = road_id;
        cars[i].speed = speed;
        cars[i].delay = delay;
    }
}

void print_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d is on road %d, traveling at %d mph with a delay of %d seconds.\n", i, cars[i].road_id, cars[i].speed, cars[i].delay);
    }
}

int main() {
    srand(time(NULL));
    init_roads();
    init_cars();

    while (1) {
        printf("Current traffic flow:\n");
        print_cars();
        move_cars();
        printf("\n");
        usleep(500000); // Sleep for half a second
    }

    return 0;
}