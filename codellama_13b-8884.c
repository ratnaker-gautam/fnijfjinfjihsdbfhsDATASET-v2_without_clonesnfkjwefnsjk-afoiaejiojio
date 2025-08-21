//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
// Traffic Light Controller Example Program

#include <stdio.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 10

// Define the traffic light structure
typedef struct {
    int state;
    int duration;
} traffic_light;

// Define the traffic light controller function
void traffic_light_controller(traffic_light* light) {
    switch (light->state) {
        case RED:
            light->duration--;
            if (light->duration == 0) {
                light->state = YELLOW;
                light->duration = YELLOW_DURATION;
            }
            break;
        case YELLOW:
            light->duration--;
            if (light->duration == 0) {
                light->state = GREEN;
                light->duration = GREEN_DURATION;
            }
            break;
        case GREEN:
            light->duration--;
            if (light->duration == 0) {
                light->state = RED;
                light->duration = RED_DURATION;
            }
            break;
    }
}

// Define the main function
int main() {
    // Create a traffic light object
    traffic_light light;
    light.state = RED;
    light.duration = RED_DURATION;

    // Loop until the user presses a key
    while (1) {
        // Update the traffic light state
        traffic_light_controller(&light);

        // Print the current state of the traffic light
        printf("Traffic light is: ");
        switch (light.state) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
        }

        // Wait for a key press
        getchar();
    }

    return 0;
}