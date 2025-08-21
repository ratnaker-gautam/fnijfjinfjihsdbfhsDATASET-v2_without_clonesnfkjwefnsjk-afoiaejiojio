//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 40  // Length of the road
#define NUM_CARS 5      // Number of cars on the road
#define EMPTY '.'       // Represents empty road space
#define CAR_SYMBOL 'C'  // Represents a car

typedef struct {
    int position;       // Position of the car on the road
    int speed;          // Speed of the car (1 or 2 positions per update)
} Car;

void initializeCars(Car cars[], int numCars);
void moveCars(Car cars[], int numCars);
void drawRoad(Car cars[], int numCars);
void clearScreen();

int main() {
    Car cars[NUM_CARS];
    initializeCars(cars, NUM_CARS);
    
    while (1) {
        clearScreen();
        drawRoad(cars, NUM_CARS);
        moveCars(cars, NUM_CARS);
        usleep(500000);  // Pause for half a second
    }
    
    return 0;
}

void initializeCars(Car cars[], int numCars) {
    srand(time(NULL));
    for (int i = 0; i < numCars; i++) {
        cars[i].position = rand() % (ROAD_LENGTH - 1); // Random initial position
        cars[i].speed = (rand() % 2) + 1;               // Speed can be 1 or 2
    }
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position += cars[i].speed;  // Move the car forward based on its speed
        if (cars[i].position >= ROAD_LENGTH) // Wrap around if it goes past road length
            cars[i].position = 0;  
    }
}

void drawRoad(Car cars[], int numCars) {
    char road[ROAD_LENGTH];
    
    for (int i = 0; i < ROAD_LENGTH; i++)
        road[i] = EMPTY;  // Initialize road as empty
    
    for (int i = 0; i < numCars; i++)
        road[cars[i].position] = CAR_SYMBOL; // Place car symbols on the road

    printf("Road: ");
    for (int i = 0; i < ROAD_LENGTH; i++)
        printf("%c", road[i]);
    
    printf("\n");
}

void clearScreen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}