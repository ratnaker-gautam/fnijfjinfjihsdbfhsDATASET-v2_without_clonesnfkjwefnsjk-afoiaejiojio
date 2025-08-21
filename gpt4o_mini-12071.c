//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_CARS 50
#define INTERSECTION_SIZE 5
#define GREEN_LIGHT_DURATION 3
#define RED_LIGHT_DURATION 2

typedef struct {
    int carId;
    int position;
} Car;

typedef struct {
    int greenLight;
    int redLight;
    int carCount;
    Car cars[MAX_CARS];
} Intersection;

void initIntersection(Intersection *intersection) {
    intersection->greenLight = 1; // Traffic light starts green
    intersection->redLight = 0;
    intersection->carCount = 0;
}

void addCar(Intersection *intersection) {
    if (intersection->carCount < MAX_CARS) {
        intersection->cars[intersection->carCount].carId = intersection->carCount + 1;
        intersection->cars[intersection->carCount].position = 0; // Start position
        intersection->carCount++;
        printf("Car %d has entered the intersection.\n", intersection->cars[intersection->carCount - 1].carId);
    }
}

void moveCars(Intersection *intersection) {
    for (int i = 0; i < intersection->carCount; i++) {
        if (intersection->cars[i].position < INTERSECTION_SIZE && intersection->greenLight) {
            intersection->cars[i].position++;
            printf("Car %d moved to position %d.\n", intersection->cars[i].carId, intersection->cars[i].position);
        }
    }
}

void simulateTraffic(Intersection *intersection) {
    for (int time = 0; time < 20; time++) { // Simulate for a total of 20 time units
        if (time % (GREEN_LIGHT_DURATION + RED_LIGHT_DURATION) < GREEN_LIGHT_DURATION) {
            intersection->greenLight = 1;
            intersection->redLight = 0;
            printf("Traffic light is GREEN.\n");
        } else {
            intersection->greenLight = 0;
            intersection->redLight = 1;
            printf("Traffic light is RED.\n");
        }

        moveCars(intersection);

        if (time % 2 == 0) {
            addCar(intersection);
        }

        sleep(1); // Sleep for a second to simulate real-time movement
    }
    
    printf("Simulation finished. Total cars processed: %d\n", intersection->carCount);
}

int main() {
    Intersection intersection;
    initIntersection(&intersection);

    srand(time(NULL)); // Seed for random car generation
    simulateTraffic(&intersection);

    return 0;
}