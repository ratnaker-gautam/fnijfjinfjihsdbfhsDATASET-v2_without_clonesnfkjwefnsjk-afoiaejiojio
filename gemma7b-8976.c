//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Define traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define number of lanes
#define LANES 3

// Define time delay between state changes
#define DELAY 5

// Create traffic light structure
typedef struct TrafficLight {
    int current_state;
    int next_state;
    int timer;
} TrafficLight;

// Create a traffic light array
TrafficLight traffic_lights[LANES];

void simulateTrafficFlow() {
    // Initialize traffic light states
    for (int i = 0; i < LANES; i++) {
        traffic_lights[i].current_state = RED;
        traffic_lights[i].next_state = YELLOW;
        traffic_lights[i].timer = DELAY;
    }

    // Simulate traffic flow for a while
    while (1) {
        for (int i = 0; i < LANES; i++) {
            // Countdown timer
            traffic_lights[i].timer--;

            // If timer is zero, change state
            if (traffic_lights[i].timer == 0) {
                traffic_lights[i].current_state = traffic_lights[i].next_state;

                // Reset timer
                traffic_lights[i].timer = DELAY;
            }

            // Print traffic light status
            switch (traffic_lights[i].current_state) {
                case RED:
                    printf("Lane %d: Red\n", i + 1);
                    break;
                case YELLOW:
                    printf("Lane %d: Yellow\n", i + 1);
                    break;
                case GREEN:
                    printf("Lane %d: Green\n", i + 1);
                    break;
            }
        }

        // Pause for a while
        sleep(1);
    }
}

int main() {
    simulateTrafficFlow();

    return 0;
}