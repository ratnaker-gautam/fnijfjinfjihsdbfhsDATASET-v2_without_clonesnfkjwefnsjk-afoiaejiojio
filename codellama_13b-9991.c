//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
/*
 * Traffic Light Controller
 *
 * This program controls the traffic lights at an intersection
 * using a state machine.
 */

#include <stdio.h>

// Define the states of the traffic light
typedef enum {
    RED,
    GREEN,
    YELLOW
} traffic_light_state_t;

// Define the traffic light struct
typedef struct {
    traffic_light_state_t state;
    int delay;
} traffic_light_t;

// Define the traffic light array
traffic_light_t traffic_lights[] = {
    { RED, 3 },
    { GREEN, 3 },
    { YELLOW, 1 }
};

// Define the number of traffic lights
#define NUM_TRAFFIC_LIGHTS (sizeof(traffic_lights) / sizeof(traffic_light_t))

// Define the main function
int main() {
    // Initialize the traffic lights
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
        traffic_lights[i].state = RED;
    }

    // Run the traffic light state machine
    while (1) {
        for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
            switch (traffic_lights[i].state) {
                case RED:
                    printf("Red light\n");
                    break;
                case GREEN:
                    printf("Green light\n");
                    break;
                case YELLOW:
                    printf("Yellow light\n");
                    break;
            }
            traffic_lights[i].state = (traffic_lights[i].state + 1) % 3;
            delay(traffic_lights[i].delay);
        }
    }

    return 0;
}

// Define the delay function
void delay(int seconds) {
    sleep(seconds);
}