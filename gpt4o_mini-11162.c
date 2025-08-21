//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_CARS 10
#define SIM_TIME 30 // Total simulation time in seconds
#define LANE_LENGTH 20

typedef struct {
    int id;
    int position; // Position on the lane
    int status;   // 0: moving, 1: stopped
} Car;

void initializeCars(Car cars[], int n) {
    for (int i = 0; i < n; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].status = 0; // Start moving
    }
}

void printRoad(Car cars[], int n) {
    char lane[LANE_LENGTH + 1];
    for (int i = 0; i < LANE_LENGTH; i++) {
        lane[i] = '.';
    }
    lane[LANE_LENGTH] = '\0'; // Null terminate the string

    for (int i = 0; i < n; i++) {
        if (cars[i].status == 0 && cars[i].position < LANE_LENGTH) {
            lane[cars[i].position] = 'C'; // C for Car
        }
    }
    
    printf("%s\n", lane);
}

void updateCars(Car cars[], int n) {
    for (int i = 0; i < n; i++) {
        if (cars[i].status == 0) {  // If moving
            cars[i].position++;
            if (cars[i].position >= LANE_LENGTH) {
                cars[i].status = 1; // Car has exited the lane
            }
        } else if (rand() % 5 == 0) { // Randomly stop cars
            cars[i].status = 0; // Start moving again
        } else {
            cars[i].status = 1; // Stop otherwise
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Car cars[MAX_CARS];
    initializeCars(cars, MAX_CARS);
    
    for (int time = 0; time < SIM_TIME; time++) {
        printf("Time: %ds\n", time);
        
        printRoad(cars, MAX_CARS);
        updateCars(cars, MAX_CARS);
        
        sleep(1); // Pause for a second (simulating real time)
        printf("\n");
    }
    
    printf("Simulation finished!\n");
    
    return 0;
}