//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_CARS 10
#define INTERSECTION_TIME 5

typedef struct {
    int id;
    int direction; // 0 = North, 1 = East, 2 = South, 3 = West
} Car;

Car traffic[MAX_CARS];
int carCount = 0;

void addCar() {
    if (carCount < MAX_CARS) {
        Car newCar;
        newCar.id = carCount + 1;
        newCar.direction = rand() % 4; // Random direction
        traffic[carCount] = newCar;
        printf("Car %d is coming from %s\n", newCar.id, 
                newCar.direction == 0 ? "North" :
                newCar.direction == 1 ? "East" :
                newCar.direction == 2 ? "South" : "West");
        carCount++;
    } else {
        printf("Traffic at maximum capacity!\n");
    }
}

void simulateTrafficFlow() {
    for (int i = 0; i < carCount; i++) {
        printf("Car %d is passing through the intersection from %s\n", 
                traffic[i].id, 
                traffic[i].direction == 0 ? "North" :
                traffic[i].direction == 1 ? "East" :
                traffic[i].direction == 2 ? "South" : "West");
        sleep(INTERSECTION_TIME); // Simulating time taken to pass the intersection
    }
    carCount = 0; // Reset for the next cycle
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    int simulationTime = 30; // Simulate for 30 seconds
    time_t startTime = time(NULL);
    
    while (difftime(time(NULL), startTime) < simulationTime) {
        sleep(1); // Wait for a second
        addCar(); // Randomly add a new car
        
        if (carCount > 0) {
            simulateTrafficFlow(); // Simulate passing cars
        }
    }

    printf("Traffic simulation ended.\n");
    return 0;
}