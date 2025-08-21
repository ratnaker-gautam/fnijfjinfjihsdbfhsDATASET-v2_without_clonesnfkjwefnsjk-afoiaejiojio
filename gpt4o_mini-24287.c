//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_TIME 60 // simulation time in seconds

typedef struct {
    int id;
    float speed; // speed in km/h
    float position; // position on the road in meters
    float timeTravelled; // time travelled in seconds
    int onRoad; // 1 if on road, 0 if off-road
} Car;

Car cars[MAX_CARS];
int carCount = 0;

// Function to generate random speed between a given range
float randomSpeed(float min, float max) {
    return min + (rand() / (RAND_MAX / (max - min)));
}

// Function to update the position of each car
void updatePositions(float timeInterval) {
    for (int i = 0; i < carCount; i++) {
        if (cars[i].onRoad) {
            cars[i].position += (cars[i].speed / 3.6) * timeInterval; // converting km/h to m/s
            cars[i].timeTravelled += timeInterval;
            if (cars[i].position >= 1000) { // If car reaches the end of the road
                cars[i].onRoad = 0; // Car is off-road
                printf("Car %d reached the end of the road after %.2f seconds.\n", cars[i].id, cars[i].timeTravelled);
            }
        }
    }
}

// Function to display the state of the cars
void displayCars() {
    printf("\nCurrent state of cars:\n");
    for (int i = 0; i < carCount; i++) {
        printf("Car ID: %d | Speed: %.2f km/h | Position: %.2f m | Time Travelled: %.2f s | On Road: %d\n",
               cars[i].id, cars[i].speed, cars[i].position, cars[i].timeTravelled, cars[i].onRoad);
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness

    // Generate cars with random speeds
    carCount = MAX_CARS;
    for (int i = 0; i < carCount; i++) {
        cars[i].id = i + 1; // Assigning ID starting from 1
        cars[i].speed = randomSpeed(50, 120); // Speed between 50 and 120 km/h
        cars[i].position = 0; // Starting position
        cars[i].timeTravelled = 0; // Time travelled
        cars[i].onRoad = 1; // Initially all cars are on the road
    }

    // Simulation loop
    for (int time = 0; time < MAX_TIME; time += 5) { // Update every 5 seconds
        updatePositions(5);
        displayCars();
        sleep(1); // Simulating the passage of time
    }

    // Summary of the simulation
    printf("\nSimulation ended after %d seconds.\n", MAX_TIME);
    int carsStillOnRoad = 0;
    for (int i = 0; i < carCount; i++) {
        if (cars[i].onRoad) {
            carsStillOnRoad++;
        }
    }
    printf("%d cars still on the road after simulation.\n", carsStillOnRoad);
    
    return 0;
}