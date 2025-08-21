//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define constants for traffic light states
#define GREEN 0
#define YELLOW 1
#define RED 2

int main() {
    // Create an array to represent the traffic light states
    int trafficLight[3] = {GREEN, YELLOW, RED};
    
    // Function to change the traffic light state
    void changeState(int state) {
        printf("Changing state to %d\n", state);
        trafficLight[state] = state;
    }
    
    // Function to print the current traffic light state
    void printState() {
        printf("Current state: ");
        for (int i = 0; i < 3; i++) {
            printf("%d ", trafficLight[i]);
        }
        printf("\n");
    }
    
    // Main loop to control the traffic light
    while (true) {
        // Print current state
        printState();
        
        // Change state based on time
        if (trafficLight[0] == GREEN && trafficLight[1] == RED && trafficLight[2] == RED) {
            printf("Changing state to RED\n");
            changeState(RED);
        } else if (trafficLight[0] == RED && trafficLight[1] == GREEN && trafficLight[2] == RED) {
            printf("Changing state to YELLOW\n");
            changeState(YELLOW);
        } else if (trafficLight[0] == RED && trafficLight[1] == RED && trafficLight[2] == GREEN) {
            printf("Changing state to GREEN\n");
            changeState(GREEN);
        } else {
            printf("No change in state\n");
        }
    }
    
    return 0;
}