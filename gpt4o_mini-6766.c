//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <unistd.h> // For sleep function

// Traffic light states
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Function prototypes
void displayTrafficLight(TrafficLightState state);
void trafficLightCycle();
void runTrafficLightSimulation();

int main() {
    runTrafficLightSimulation();
    return 0;
}

// Function to display the state of the traffic light
void displayTrafficLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\nTraffic Light is RED (Stop)\n");
            break;
        case GREEN:
            printf("\nTraffic Light is GREEN (Go)\n");
            break;
        case YELLOW:
            printf("\nTraffic Light is YELLOW (Caution)\n");
            break;
        default:
            printf("\nInvalid Traffic Light State\n");
            break;
    }
}

// Function to implement the traffic light cycle
void trafficLightCycle() {
    // Red light for 10 seconds
    displayTrafficLight(RED);
    sleep(10);
    
    // Green light for 10 seconds
    displayTrafficLight(GREEN);
    sleep(10);
    
    // Yellow light for 5 seconds
    displayTrafficLight(YELLOW);
    sleep(5);
}

// Function to run the traffic light simulation
void runTrafficLightSimulation() {
    printf("Traffic Light Simulation Running...\n");
    
    while (1) {
        trafficLightCycle();
    }

    printf("\nTraffic Light Simulation Ended.\n");
}