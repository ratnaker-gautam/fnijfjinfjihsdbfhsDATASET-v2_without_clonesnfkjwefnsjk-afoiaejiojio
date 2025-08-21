//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_ROADS 10
#define MAX_SPEED 100

typedef struct {
    int x, y;
    int speed;
    int destination;
} Car;

typedef struct {
    int start, end;
    int length;
    int lanes;
} Road;

Car cars[MAX_CARS];
Road roads[MAX_ROADS];
int num_cars = 0;
int num_roads = 0;

void init_traffic() {
    srand(time(NULL));
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % 1000;
        cars[i].y = rand() % 1000;
        cars[i].speed = rand() % MAX_SPEED;
        cars[i].destination = rand() % MAX_ROADS;
    }
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].start = rand() % 1000;
        roads[i].end = rand() % 1000;
        roads[i].length = rand() % 1000;
        roads[i].lanes = rand() % 10;
    }
}

void update_traffic() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x += cars[i].speed;
        cars[i].y += cars[i].speed;
        if (cars[i].x > roads[cars[i].destination].end) {
            cars[i].x = roads[cars[i].destination].start;
        }
        if (cars[i].y > roads[cars[i].destination].end) {
            cars[i].y = roads[cars[i].destination].start;
        }
    }
}

void draw_traffic() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
    }
}

int main() {
    init_traffic();
    update_traffic();
    draw_traffic();
    return 0;
}