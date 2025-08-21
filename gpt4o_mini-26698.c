//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define TIME_STEP 1
#define MAX_CARS 10
#define ROAD_LENGTH 50

typedef struct {
    int position;
    char symbol; // A unique symbol for each car
    int speed; // Speed of the car
} Car;

void initializeCars(Car *cars, int count);
void moveCars(Car *cars, int count);
void printRoad(Car *cars, int count);
int randSpeed();

int main() {
    Car cars[MAX_CARS];
    int carCount = rand() % MAX_CARS + 1; // Random number of cars between 1 and MAX_CARS

    srand(time(NULL)); // Seed the random number generator
    initializeCars(cars, carCount);

    // The surreal routine that animates the vehicles in a whimsical dance 
    while (1) {
        printRoad(cars, carCount);
        moveCars(cars, carCount);
        sleep(TIME_STEP); // Slow down the simulation for visibility
        system("clear"); // Clear the terminal for next frame
    }

    return 0;
}

void initializeCars(Car *cars, int count) {
    for (int i = 0; i < count; i++) {
        cars[i].position = 0; // Start all cars at position 0
        cars[i].symbol = 'A' + i; // Assign symbol from A to J
        cars[i].speed = randSpeed(); // Assign random speed
    }
}

void moveCars(Car *cars, int count) {
    for (int i = 0; i < count; i++) {
        cars[i].position += cars[i].speed; // Move car by its speed

        // Wrap around if it goes past the road length
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0; // Reset position to zero
            cars[i].speed = randSpeed(); // Assign a new random speed
        }
    }
}

void printRoad(Car *cars, int count) {
    char road[ROAD_LENGTH] = { ' ' }; // Create a clear road

    // Place cars on the road
    for (int i = 0; i < count; i++) {
        road[cars[i].position] = cars[i].symbol; // Car's symbol on the road
    }

    // Print the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        putchar(road[i]);
    }
    putchar('\n');

    // Echo a surreal note about the motion of the cars
    printf("Cars are dancing, swaying like leaves in a cosmic wind.\n");
}

int randSpeed() {
    return (rand() % 3) + 1; // Random speed between 1 and 3
}