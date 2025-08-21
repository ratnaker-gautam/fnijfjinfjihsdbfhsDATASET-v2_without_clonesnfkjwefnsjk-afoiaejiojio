//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum { RED, YELLOW, GREEN } TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // duration in seconds
} TrafficLight;

TrafficLight trafficLight;

void changeLight() {
    switch (trafficLight.state) {
        case RED:
            trafficLight.state = GREEN;
            trafficLight.duration = 5; // Green for 5 seconds
            printf("Traffic light changed to GREEN\n");
            break;
        case GREEN:
            trafficLight.state = YELLOW;
            trafficLight.duration = 2; // Yellow for 2 seconds
            printf("Traffic light changed to YELLOW\n");
            break;
        case YELLOW:
            trafficLight.state = RED;
            trafficLight.duration = 5; // Red for 5 seconds
            printf("Traffic light changed to RED\n");
            break;
    }
}

void signalHandler(int signum) {
    printf("Traffic light controller is shutting down...\n");
    exit(0);
}

int main() {
    // Register signal handler for graceful shutdown
    signal(SIGINT, signalHandler);
    
    // Initialize the traffic light to RED
    trafficLight.state = RED;
    trafficLight.duration = 5;

    printf("Traffic light simulator is running...\n");
    
    while (1) {
        switch (trafficLight.state) {
            case RED:
                printf("RED Light ON. Vehicles must STOP!\n");
                break;
            case YELLOW:
                printf("YELLOW Light ON. Vehicles should prepare to STOP!\n");
                break;
            case GREEN:
                printf("GREEN Light ON. Vehicles can GO!\n");
                break;
        }
        
        sleep(trafficLight.duration); // Wait for the current light duration
        changeLight(); // Change to the next light
    }

    return 0; // This line won't be reached due to the infinite loop
}