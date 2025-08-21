//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 1000

typedef struct {
    int id;
    int road;
    int speed;
    int time;
} Car;

int roads[MAX_ROADS];
Car cars[MAX_CARS];

void init_roads() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = rand() % 10; // Random speed limit between 1 and 10
    }
}

void init_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].road = rand() % MAX_ROADS;
        cars[i].speed = rand() % 10; // Random speed between 1 and 10
        cars[i].time = 0;
    }
}

void print_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].road!= -1) {
            printf("%d: Road %d, Speed %d, Time %d\n", cars[i].id, cars[i].road, cars[i].speed, cars[i].time);
        }
    }
}

void move_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].road!= -1) {
            int distance = cars[i].speed * (MAX_TIME - cars[i].time);
            if (distance > roads[cars[i].road]) {
                distance = roads[cars[i].road];
            }
            cars[i].time += distance;
            if (cars[i].time >= MAX_TIME) {
                cars[i].road = -1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_roads();
    init_cars();

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        print_cars();
        move_cars();
        sleep(1);
    }

    return 0;
}