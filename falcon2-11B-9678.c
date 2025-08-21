//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_INTERSECTIONS 3
#define NUM_LANES 3
#define NUM_VEHICLES 20

// Define data structures for vehicles and intersections
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
    int lane;
    int intersection;
} Vehicle;

typedef struct {
    int lane;
    int direction;
} Intersection;

Vehicle vehicles[NUM_VEHICLES];
Intersection intersections[NUM_INTERSECTIONS];
int num_intersections = 0;
int num_vehicles = 0;
int num_lanes = 0;

// Function to initialize the simulation
void initialize() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = rand() % 1000;
        vehicles[i].y = rand() % 1000;
        vehicles[i].speed = 1;
        vehicles[i].direction = rand() % 4;
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].intersection = -1;
    }

    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        intersections[i].lane = rand() % NUM_LANES;
        intersections[i].direction = rand() % 4;
    }
}

// Function to update the simulation
void update() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        if (vehicles[i].intersection == -1) {
            vehicles[i].x += vehicles[i].speed;
            vehicles[i].y += vehicles[i].speed;
        } else {
            if (vehicles[i].direction == 0) {
                if (vehicles[i].lane == 0 || vehicles[i].lane == 2) {
                    vehicles[i].x += vehicles[i].speed;
                } else {
                    vehicles[i].x -= vehicles[i].speed;
                }
                vehicles[i].y += vehicles[i].speed;
            } else if (vehicles[i].direction == 1) {
                if (vehicles[i].lane == 1 || vehicles[i].lane == 0) {
                    vehicles[i].x -= vehicles[i].speed;
                } else {
                    vehicles[i].x += vehicles[i].speed;
                }
                vehicles[i].y += vehicles[i].speed;
            } else if (vehicles[i].direction == 2) {
                if (vehicles[i].lane == 2 || vehicles[i].lane == 1) {
                    vehicles[i].x -= vehicles[i].speed;
                } else {
                    vehicles[i].x += vehicles[i].speed;
                }
                vehicles[i].y += vehicles[i].speed;
            } else {
                if (vehicles[i].lane == 1) {
                    vehicles[i].x -= vehicles[i].speed;
                } else if (vehicles[i].lane == 0) {
                    vehicles[i].x += vehicles[i].speed;
                } else {
                    vehicles[i].x += vehicles[i].speed;
                }
                vehicles[i].y -= vehicles[i].speed;
            }
        }
    }
}

// Function to check for collisions at intersections
void check_collisions() {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        if (intersections[i].direction == 0) {
            if (vehicles[vehicles[i].x + intersections[i].lane].direction == 0 && vehicles[vehicles[i].x + intersections[i].lane].direction == 1) {
                printf("Collision at intersection %d\n", i);
                vehicles[vehicles[i].x + intersections[i].lane].speed = 0;
            }
        } else if (intersections[i].direction == 1) {
            if (vehicles[vehicles[i].x - intersections[i].lane].direction == 0 && vehicles[vehicles[i].x - intersections[i].lane].direction == 1) {
                printf("Collision at intersection %d\n", i);
                vehicles[vehicles[i].x - intersections[i].lane].speed = 0;
            }
        } else if (intersections[i].direction == 2) {
            if (vehicles[vehicles[i].y - intersections[i].lane].direction == 0 && vehicles[vehicles[i].y - intersections[i].lane].direction == 1) {
                printf("Collision at intersection %d\n", i);
                vehicles[vehicles[i].y - intersections[i].lane].speed = 0;
            }
        } else {
            if (vehicles[vehicles[i].y + intersections[i].lane].direction == 0 && vehicles[vehicles[i].y + intersections[i].lane].direction == 1) {
                printf("Collision at intersection %d\n", i);
                vehicles[vehicles[i].y + intersections[i].lane].speed = 0;
            }
        }
    }
}

// Function to print the current state of the simulation
void print_simulation() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf("Vehicle %d: x = %d, y = %d, speed = %d, direction = %d, lane = %d\n", i, vehicles[i].x, vehicles[i].y, vehicles[i].speed, vehicles[i].direction, vehicles[i].lane);
    }
    printf("Intersection 1: lane = %d, direction = %d\n", intersections[0].lane, intersections[0].direction);
    printf("Intersection 2: lane = %d, direction = %d\n", intersections[1].lane, intersections[1].direction);
    printf("Intersection 3: lane = %d, direction = %d\n", intersections[2].lane, intersections[2].direction);
}

// Main function
int main() {
    srand(time(0));
    initialize();
    for (int i = 0; i < 100; i++) {
        update();
        check_collisions();
        print_simulation();
    }
    return 0;
}