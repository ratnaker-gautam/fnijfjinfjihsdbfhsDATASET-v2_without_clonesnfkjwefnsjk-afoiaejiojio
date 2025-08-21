//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_STEERING 90

// Structure to represent the vehicle
struct Vehicle {
    int x;
    int y;
    int speed;
    int steering;
};

// Function to initialize the vehicle
void initVehicle(struct Vehicle *v) {
    v->x = 0;
    v->y = 0;
    v->speed = 0;
    v->steering = 0;
}

// Function to update the vehicle's position and orientation
void updateVehicle(struct Vehicle *v, int steering) {
    int x = v->x + v->speed * cos(v->steering);
    int y = v->y + v->speed * sin(v->steering);
    v->x = x;
    v->y = y;
}

// Function to control the vehicle's steering
void controlVehicle(struct Vehicle *v, int steering) {
    if (steering < 0) {
        v->steering = MAX_STEERING + v->steering;
    } else if (steering > MAX_STEERING) {
        v->steering = -MAX_STEERING - v->steering;
    }
}

// Function to print the vehicle's position and orientation
void printVehicle(struct Vehicle *v) {
    printf("X: %d, Y: %d, Speed: %d, Steering: %d\n", v->x, v->y, v->speed, v->steering);
}

int main() {
    struct Vehicle v;
    initVehicle(&v);

    srand(time(NULL));

    while (1) {
        int steering = rand() % 180;
        controlVehicle(&v, steering);
        updateVehicle(&v, steering);
        printVehicle(&v);
        printf("\n");
    }

    return 0;
}