//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLight;

typedef struct {
    TrafficLight vehicleLight;
    TrafficLight pedestrianLight;
} TrafficSystem;

void displayLights(TrafficSystem *system) {
    printf("\n================== Traffic Light Status ==================\n");
    printf("Vehicle Light: %s\n", system->vehicleLight == RED ? "RED" : (system->vehicleLight == YELLOW ? "YELLOW" : "GREEN"));
    printf("Pedestrian Light: %s\n", system->pedestrianLight == RED ? "RED" : (system->pedestrianLight == YELLOW ? "YELLOW" : "GREEN"));
    printf("==========================================================\n");
}

void changeLights(TrafficSystem *system) {
    if (system->vehicleLight == RED) {
        system->vehicleLight = GREEN;
        system->pedestrianLight = RED;
    } else if (system->vehicleLight == GREEN) {
        system->vehicleLight = YELLOW;
        system->pedestrianLight = RED;
    } else {
        system->vehicleLight = RED;
        system->pedestrianLight = GREEN;
    }
}

void pedestrianRequest(TrafficSystem *system) {
    if (system->vehicleLight == GREEN) {
        system->vehicleLight = YELLOW; // Change to yellow first
        printf("Pedestrian Request Received: Switched vehicle light to YELLOW.\n");
    }
}

int main() {
    TrafficSystem system = {RED, GREEN}; // Initial state: Vehicle light RED, Pedestrian light GREEN
    int cycles = 0;

    while (cycles < 10) { // Simulate traffic lights for 10 cycles
        displayLights(&system);
        sleep(1); // Pause for a second

        changeLights(&system);
        
        // Random pedestrian request simulation
        if (rand() % 2) { // 50% chance of a pedestrian request
            pedestrianRequest(&system);
        }

        sleep(2); // Pause for two seconds to simulate light duration
        cycles++;
    }

    printf("Traffic light simulation ended.\n");
    return 0;
}