//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
// Traffic Light Controller in Claude Shannon style

#include <stdio.h>

// Define the states of the traffic light
enum traffic_light_state { RED, YELLOW, GREEN };

// Define the number of traffic lights
#define NUM_TRAFFIC_LIGHTS 4

// Define the time to wait for each state
#define RED_TIME 10
#define YELLOW_TIME 2
#define GREEN_TIME 30

// Define the traffic light struct
struct traffic_light {
    enum traffic_light_state state;
    int time;
};

// Define the traffic lights array
struct traffic_light traffic_lights[NUM_TRAFFIC_LIGHTS];

// Define the current traffic light index
int current_traffic_light = 0;

// Define the function to update the traffic light state
void update_traffic_light_state(struct traffic_light *light) {
    switch (light->state) {
        case RED:
            light->state = YELLOW;
            light->time = YELLOW_TIME;
            break;
        case YELLOW:
            light->state = GREEN;
            light->time = GREEN_TIME;
            break;
        case GREEN:
            light->state = RED;
            light->time = RED_TIME;
            break;
    }
}

// Define the function to update the traffic lights
void update_traffic_lights(void) {
    struct traffic_light *light = &traffic_lights[current_traffic_light];
    update_traffic_light_state(light);
    current_traffic_light = (current_traffic_light + 1) % NUM_TRAFFIC_LIGHTS;
}

// Define the main function
int main(void) {
    // Initialize the traffic lights
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
        traffic_lights[i].state = RED;
        traffic_lights[i].time = RED_TIME;
    }

    // Loop forever
    while (1) {
        // Update the traffic lights
        update_traffic_lights();

        // Print the current state
        printf("Traffic light %d is %s\n", current_traffic_light, traffic_lights[current_traffic_light].state == RED ? "red" : traffic_lights[current_traffic_light].state == YELLOW ? "yellow" : "green");

        // Wait for the next state
        sleep(traffic_lights[current_traffic_light].time);
    }

    return 0;
}