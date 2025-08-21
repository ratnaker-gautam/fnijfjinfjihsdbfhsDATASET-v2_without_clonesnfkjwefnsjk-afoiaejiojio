//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <unistd.h> // for sleep function
#include <stdlib.h>

// Traffic Light states
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Function prototypes
void displayLight(TrafficLightState state);
void trafficLightController();

// Main function
int main() {
    printf("Starting the Traffic Light Controller...\n");
    trafficLightController();
    return 0;
}

// Function to display the current light state
void displayLight(TrafficLightState state) {
    switch(state) {
        case RED:
            printf("\x1B[31mRED LIGHT - STOP! \x1B[0m\n");
            break;
        case GREEN:
            printf("\x1B[32mGREEN LIGHT - GO! \x1B[0m\n");
            break;
        case YELLOW:
            printf("\x1B[33mYELLOW LIGHT - GET READY! \x1B[0m\n");
            break;
    }
}

// Traffic light controller function
void trafficLightController() {
    TrafficLightState currentState = RED;
    
    while(1) {
        // RED light duration
        displayLight(RED);
        sleep(5); // 5 seconds
        
        // GREEN light duration
        displayLight(GREEN);
        sleep(5); // 5 seconds

        // YELLOW light duration
        displayLight(YELLOW);
        sleep(2); // 2 seconds
    }
}