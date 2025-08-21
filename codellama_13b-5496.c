//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: sophisticated
// C Traffic Light Controller Example Program

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Define the states of the traffic light
enum TrafficLightState {
    RED,
    YELLOW,
    GREEN
};

// Define the traffic light structure
struct TrafficLight {
    int id;
    enum TrafficLightState state;
    int duration;
    int current_cycle_time;
};

// Function to initialize the traffic light
void initialize_traffic_light(struct TrafficLight* traffic_light, int id, enum TrafficLightState state, int duration) {
    traffic_light->id = id;
    traffic_light->state = state;
    traffic_light->duration = duration;
    traffic_light->current_cycle_time = 0;
}

// Function to update the traffic light state
void update_traffic_light_state(struct TrafficLight* traffic_light) {
    // Update the current cycle time
    traffic_light->current_cycle_time++;

    // Check if the current cycle time is greater than the duration
    if (traffic_light->current_cycle_time > traffic_light->duration) {
        // Reset the current cycle time
        traffic_light->current_cycle_time = 0;

        // Update the state
        switch (traffic_light->state) {
            case RED:
                traffic_light->state = YELLOW;
                break;
            case YELLOW:
                traffic_light->state = GREEN;
                break;
            case GREEN:
                traffic_light->state = RED;
                break;
        }
    }
}

// Function to print the traffic light state
void print_traffic_light_state(struct TrafficLight* traffic_light) {
    printf("Traffic Light %d: %s\n", traffic_light->id, traffic_light->state == RED ? "Red" : traffic_light->state == YELLOW ? "Yellow" : "Green");
}

int main() {
    // Initialize the traffic lights
    struct TrafficLight traffic_lights[3];
    initialize_traffic_light(&traffic_lights[0], 1, RED, 10);
    initialize_traffic_light(&traffic_lights[1], 2, YELLOW, 20);
    initialize_traffic_light(&traffic_lights[2], 3, GREEN, 30);

    // Update the traffic light states
    for (int i = 0; i < 3; i++) {
        update_traffic_light_state(&traffic_lights[i]);
        print_traffic_light_state(&traffic_lights[i]);
    }

    return 0;
}