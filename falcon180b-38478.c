//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 50
#define MAX_SPEED 100
#define MIN_SPEED 10
#define ROAD_LENGTH 1000
#define CAR_LENGTH 50

struct car {
    int id;
    int speed;
    int position;
    int road;
};

struct road {
    int length;
    struct car cars[NUM_CARS];
};

void init_road(struct road *road) {
    road->length = ROAD_LENGTH;
    for (int i = 0; i < NUM_CARS; i++) {
        road->cars[i].id = i + 1;
        road->cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        road->cars[i].position = 0;
        road->cars[i].road = road;
    }
}

void move_car(struct car *car) {
    car->position += car->speed;
    if (car->position >= ROAD_LENGTH) {
        car->position = 0;
    }
}

void update_road(struct road *road) {
    for (int i = 0; i < NUM_CARS; i++) {
        move_car(&road->cars[i]);
    }
}

int main() {
    srand(time(NULL));
    struct road roads[NUM_ROADS];
    for (int i = 0; i < NUM_ROADS; i++) {
        init_road(&roads[i]);
    }
    while (1) {
        system("clear");
        for (int i = 0; i < NUM_ROADS; i++) {
            printf("Road %d:\n", i + 1);
            for (int j = 0; j < NUM_CARS; j++) {
                struct car *car = &roads[i].cars[j];
                int x = car->position * 50;
                printf("  Car %d (%d km/h) at position %d\n", car->id, car->speed, x);
            }
        }
        printf("\nPress any key to continue...\n");
        getchar();
        update_road(roads);
    }
    return 0;
}