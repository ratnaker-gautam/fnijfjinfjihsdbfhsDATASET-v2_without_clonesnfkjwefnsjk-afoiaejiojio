//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define GREEN 32
#define YELLOW 33
#define RED 31

// Function to clear the console
void clearConsole() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

// Function to display the cars and traffic light
void displayRoad(char road[ROAD_LENGTH], int light) {
    clearConsole();
    printf("Traffic Light: ");
    
    if (light == 1) {
        printf("\033[%dmGreen\033[0m\n", GREEN);
    } else if (light == 2) {
        printf("\033[%dmYellow\033[0m\n", YELLOW);
    } else {
        printf("\033[%dmRed\033[0m\n", RED);
    }
    
    for (int i = 0; i < ROAD_LENGTH; i++) {
        if (road[i] == 'C') {
            printf("[🚗]");
        } else {
            printf("[   ]");
        }
    }
    printf("\n");
}

// Function to simulate cars moving on the road
void simulateTrafficFlow() {
    char road[ROAD_LENGTH] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
    int light = 1; // 1: Green, 2: Yellow, 3: Red
    int carPositions[NUM_CARS] = {0}; // Initial positions for each car
    int totalTime = 30; // Total simulation time in seconds

    for (int time = 0; time < totalTime; time++) {
        // Updating the traffic light
        if (light == 1) {
            sleep(5); // Green for 5 seconds
            light = 2; // Change to yellow
        } else if (light == 2) {
            sleep(2); // Yellow for 2 seconds
            light = 3; // Change to red
        } else {
            sleep(5); // Red for 5 seconds
            light = 1; // Change to green
        }

        // Clear the road for the new simulation state
        for (int i = 0; i < ROAD_LENGTH; i++) {
            road[i] = ' ';
        }

        // Move cars based on the current traffic light
        if (light == 1) { // Only move cars if the light is green
            for (int i = 0; i < NUM_CARS; i++) {
                if (carPositions[i] < ROAD_LENGTH - 1) {
                    carPositions[i]++;
                }
            }
        }

        // Place the cars on the road
        for (int i = 0; i < NUM_CARS; i++) {
            if (carPositions[i] < ROAD_LENGTH) {
                road[carPositions[i]] = 'C';
            }
        }

        displayRoad(road, light);
    }
}

int main() {
    printf("🚦 Welcome to the Cheerful Traffic Flow Simulation! 🚦\n");
    printf("Watch the cars go by as they obey the traffic lights! 🚗💨\n");
    simulateTrafficFlow();
    printf("🚥 Simulation Finished! Thank you for watching! 🚥\n");
    return 0;
}