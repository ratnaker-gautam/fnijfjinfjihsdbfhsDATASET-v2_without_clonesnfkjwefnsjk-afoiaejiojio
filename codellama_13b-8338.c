//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
// Traffic Light Controller Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define constants
#define NUM_LIGHTS 4
#define LIGHT_RED 0
#define LIGHT_YELLOW 1
#define LIGHT_GREEN 2
#define LIGHT_OFF 3

// Define structure for traffic light
typedef struct {
    int id;
    int state;
    int duration;
} Light;

// Define array of traffic lights
Light lights[NUM_LIGHTS] = {
    {1, LIGHT_OFF, 0},
    {2, LIGHT_OFF, 0},
    {3, LIGHT_OFF, 0},
    {4, LIGHT_OFF, 0}
};

// Define function to update traffic light state
void update_light_state(int light_id, int state) {
    lights[light_id].state = state;
    lights[light_id].duration = 0;
}

// Define function to update traffic light duration
void update_light_duration(int light_id, int duration) {
    lights[light_id].duration = duration;
}

// Define function to get current traffic light state
int get_light_state(int light_id) {
    return lights[light_id].state;
}

// Define function to get current traffic light duration
int get_light_duration(int light_id) {
    return lights[light_id].duration;
}

// Define function to increment traffic light duration
void increment_light_duration(int light_id) {
    lights[light_id].duration++;
}

// Define function to reset traffic light duration
void reset_light_duration(int light_id) {
    lights[light_id].duration = 0;
}

// Define function to run traffic light simulation
void run_light_simulation(int light_id, int num_cycles) {
    for (int i = 0; i < num_cycles; i++) {
        // Get current state of traffic light
        int current_state = get_light_state(light_id);

        // Increment duration of traffic light
        increment_light_duration(light_id);

        // Check if traffic light duration has reached its maximum
        if (get_light_duration(light_id) == 10) {
            // Update traffic light state
            update_light_state(light_id, (current_state + 1) % NUM_LIGHTS);

            // Reset traffic light duration
            reset_light_duration(light_id);
        }
    }
}

int main() {
    // Initialize traffic light simulation
    run_light_simulation(1, 100);

    // Print traffic light state and duration
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Traffic light %d: state = %d, duration = %d\n", i + 1, get_light_state(i), get_light_duration(i));
    }

    return 0;
}