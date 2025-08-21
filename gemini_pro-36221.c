//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Traffic light states
enum light_state {
    RED,
    YELLOW,
    GREEN
};

// Traffic light colors
enum light_color {
    OFF,
    RED_COLOR,
    YELLOW_COLOR,
    GREEN_COLOR
};

// Traffic light data structure
struct traffic_light {
    enum light_state state;
    enum light_color color;
    int time_remaining;
};

// Function to initialize a traffic light
void init_traffic_light(struct traffic_light *light) {
    light->state = RED;
    light->color = OFF;
    light->time_remaining = 10;
}

// Function to update the traffic light state
void update_traffic_light(struct traffic_light *light) {
    switch (light->state) {
        case RED:
            if (light->time_remaining == 0) {
                light->state = YELLOW;
                light->time_remaining = 5;
            } else {
                light->time_remaining--;
            }
            break;
        case YELLOW:
            if (light->time_remaining == 0) {
                light->state = GREEN;
                light->time_remaining = 10;
            } else {
                light->time_remaining--;
            }
            break;
        case GREEN:
            if (light->time_remaining == 0) {
                light->state = RED;
                light->time_remaining = 10;
            } else {
                light->time_remaining--;
            }
            break;
    }

    // Update the traffic light color
    switch (light->state) {
        case RED:
            light->color = RED_COLOR;
            break;
        case YELLOW:
            light->color = YELLOW_COLOR;
            break;
        case GREEN:
            light->color = GREEN_COLOR;
            break;
    }
}

// Function to print the traffic light state
void print_traffic_light(struct traffic_light *light) {
    switch (light->state) {
        case RED:
            printf("RED\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
        case GREEN:
            printf("GREEN\n");
            break;
    }
}

int main() {
    // Create a traffic light
    struct traffic_light light;

    // Initialize the traffic light
    init_traffic_light(&light);

    // Update the traffic light state 100 times
    for (int i = 0; i < 100; i++) {
        update_traffic_light(&light);
    }

    // Print the final traffic light state
    print_traffic_light(&light);

    return 0;
}