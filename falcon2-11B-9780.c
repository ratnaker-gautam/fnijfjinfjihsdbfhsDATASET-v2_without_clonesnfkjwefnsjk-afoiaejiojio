//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ROADS 100
#define MAX_VEHICLES 1000

typedef struct {
    int id;
    int start;
    int end;
    int speed;
    int direction;
} Vehicle;

typedef struct {
    int id;
    int length;
    int start;
    int end;
} Road;

int main() {
    // Initialize vehicles and roads
    Vehicle vehicles[MAX_VEHICLES];
    Road roads[MAX_ROADS];
    int numVehicles = 0;
    int numRoads = 0;

    // Generate random vehicles and roads
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].start = rand() % 100;
        vehicles[i].end = rand() % 100;
        vehicles[i].speed = (rand() % 10) + 1;
        vehicles[i].direction = rand() % 2 == 0? 1 : -1;
        numVehicles++;
    }

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].length = rand() % 100;
        roads[i].start = rand() % 100;
        roads[i].end = rand() % 100;
        numRoads++;
    }

    // Calculate time steps
    int timeSteps = 1000;
    double timeStep = 1.0 / timeSteps;

    // Calculate vehicle positions
    for (int i = 0; i < timeSteps; i++) {
        for (int j = 0; j < numVehicles; j++) {
            int currentPosition = vehicles[j].start;
            int newPosition = currentPosition + (int)(vehicles[j].speed * timeStep * vehicles[j].direction);
            if (newPosition >= 100) {
                newPosition -= 100;
            }
            if (newPosition < 0) {
                newPosition += 100;
            }
            vehicles[j].start = newPosition;
        }

        // Check for collisions
        for (int j = 0; j < numVehicles; j++) {
            for (int k = 0; k < numVehicles; k++) {
                if (j!= k && (vehicles[j].start == vehicles[k].start || vehicles[j].end == vehicles[k].end)) {
                    printf("Collision between vehicles %d and %d at position %d\n", j, k, vehicles[j].start);
                    exit(1);
                }
            }
        }

        // Update vehicle positions
        for (int j = 0; j < numVehicles; j++) {
            int currentPosition = vehicles[j].start;
            int newPosition = currentPosition + (int)(vehicles[j].speed * timeStep * vehicles[j].direction);
            if (newPosition >= 100) {
                newPosition -= 100;
            }
            if (newPosition < 0) {
                newPosition += 100;
            }
            vehicles[j].start = newPosition;
        }

        // Check for road intersections
        for (int j = 0; j < numRoads; j++) {
            int currentPosition = roads[j].start;
            int newPosition = currentPosition + roads[j].length;
            if (newPosition >= 100) {
                newPosition -= 100;
            }
            if (newPosition < 0) {
                newPosition += 100;
            }
            if (newPosition!= roads[j].end) {
                printf("Road %d intersects with itself at position %d\n", j, newPosition);
                exit(1);
            }
        }

        // Update road positions
        for (int j = 0; j < numRoads; j++) {
            int currentPosition = roads[j].start;
            int newPosition = currentPosition + roads[j].length;
            if (newPosition >= 100) {
                newPosition -= 100;
            }
            if (newPosition < 0) {
                newPosition += 100;
            }
            roads[j].start = newPosition;
        }
    }

    return 0;
}