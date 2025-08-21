//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 1000
#define MAX_CARS 100
#define MAX_SPEED 100
#define MIN_SPEED 10
#define MAX_ACCELERATION 10
#define MIN_ACCELERATION -10

typedef struct car {
    int id;
    int position;
    int speed;
    int acceleration;
} car;

void initialize_car(car *c, int id) {
    c->id = id;
    c->position = rand() % ROAD_LENGTH;
    c->speed = MIN_SPEED + rand() % (MAX_SPEED - MIN_SPEED);
    c->acceleration = MIN_ACCELERATION + rand() % (MAX_ACCELERATION - MIN_ACCELERATION);
}

void move_car(car *c) {
    c->speed += c->acceleration;
    if (c->speed < MIN_SPEED) {
        c->speed = MIN_SPEED;
    } else if (c->speed > MAX_SPEED) {
        c->speed = MAX_SPEED;
    }
    c->position += c->speed;
    if (c->position < 0) {
        c->position = 0;
    } else if (c->position > ROAD_LENGTH) {
        c->position = ROAD_LENGTH;
    }
}

void print_car(car *c) {
    printf("Car %d: position = %d, speed = %d, acceleration = %d\n", c->id, c->position, c->speed, c->acceleration);
}

int main() {
    srand(time(NULL));
    car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        initialize_car(&cars[i], i);
    }
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < MAX_CARS; j++) {
            move_car(&cars[j]);
        }
    }
    for (int i = 0; i < MAX_CARS; i++) {
        print_car(&cars[i]);
    }
    return 0;
}