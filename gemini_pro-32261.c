//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the number of traffic lights
#define NUM_TRAFFIC_LIGHTS 3

// Define the states of the traffic light (on/off)
enum state {
    OFF = 0,
    ON = 1
};

// Define the traffic lights
struct traffic_light {
    int id;
    enum state state;
};

// Create an array of traffic lights
struct traffic_light traffic_lights[NUM_TRAFFIC_LIGHTS];

// Initialize the traffic lights
void init_traffic_lights() {
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
        traffic_lights[i].id = i;
        traffic_lights[i].state = OFF;
    }
}

// Update the state of the traffic lights
void update_traffic_lights() {
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
        // If the traffic light is on, turn it off
        if (traffic_lights[i].state == ON) {
            traffic_lights[i].state = OFF;
        } 
        // Otherwise, turn it on
        else {
            traffic_lights[i].state = ON;
        }
    }
}

// Print the state of the traffic lights
void print_traffic_lights() {
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
        printf("Traffic light %d: %s\n", traffic_lights[i].id, traffic_lights[i].state == ON ? "ON" : "OFF");
    }
}

// Main function
int main() {
    // Initialize the traffic lights
    init_traffic_lights();

    // Update the traffic lights every second
    while (1) {
        update_traffic_lights();
        print_traffic_lights();
        sleep(1);
    }

    return 0;
}