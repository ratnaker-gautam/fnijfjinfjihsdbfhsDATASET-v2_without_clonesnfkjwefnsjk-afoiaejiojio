//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_CARS 10
#define EAST_WEST 0
#define NORTH_SOUTH 1

typedef struct {
    int id;
    int direction; // 0 for east-west, 1 for north-south
    int speed;     // speed of the car
    int position;  // current position in the intersection
} Car;

void initCar(Car *car, int id, int direction) {
    car->id = id;
    car->direction = direction;
    car->speed = rand() % 3 + 1; // Speed between 1 and 3
    car->position = 0;
}

void displayTrafficLight(int direction) {
    if (direction == EAST_WEST) {
        printf("Traffic light for East-West: GREEN\n");
    } else {
        printf("Traffic light for North-South: RED\n");
    }
}

void moveCars(Car *cars, int carCount, int trafficLight) {
    for (int i = 0; i < carCount; i++) {
        if (cars[i].direction == trafficLight) {
            cars[i].position += cars[i].speed;
            printf("Car %d (Direction %s) is at position %d\n", 
                    cars[i].id, 
                    trafficLight == EAST_WEST ? "East-West" : "North-South", 
                    cars[i].position);
        } else {
            printf("Car %d (Direction %s) is waiting at the light.\n", 
                    cars[i].id, 
                    trafficLight == EAST_WEST ? "North-South" : "East-West");
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    Car cars[MAX_CARS];
    
    // Initialize cars with random directions
    for (int i = 0; i < MAX_CARS; i++) {
        initCar(&cars[i], i + 1, rand() % 2);
    }
    
    int trafficLight = EAST_WEST;

    for (int cycle = 0; cycle < 10; cycle++) {
        printf("\nCycle %d\n", cycle + 1);
        displayTrafficLight(trafficLight);
        moveCars(cars, MAX_CARS, trafficLight);
        
        // Switch traffic lights
        trafficLight = (trafficLight == EAST_WEST) ? NORTH_SOUTH : EAST_WEST;
        
        // Make the simulation feel more real
        sleep(3);
    }

    printf("Simulation complete.\n");
    return 0;
}