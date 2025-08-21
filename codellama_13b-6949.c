//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: peaceful
// Traffic Light Controller
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the traffic light states
enum TrafficLightState {
    RED,
    YELLOW,
    GREEN,
    UNKNOWN
};

// Define the traffic light structure
struct TrafficLight {
    char* name;
    enum TrafficLightState state;
    int duration;
};

// Define the traffic light controller structure
struct TrafficLightController {
    struct TrafficLight* lights;
    int num_lights;
    int current_light;
};

// Initialize the traffic light controller
void init_traffic_light_controller(struct TrafficLightController* controller) {
    controller->current_light = 0;
    for (int i = 0; i < controller->num_lights; i++) {
        controller->lights[i].state = UNKNOWN;
    }
}

// Update the traffic light controller
void update_traffic_light_controller(struct TrafficLightController* controller) {
    // Get the current traffic light
    struct TrafficLight* current_light = &controller->lights[controller->current_light];

    // Update the traffic light state
    switch (current_light->state) {
        case RED:
            current_light->state = YELLOW;
            current_light->duration = 5;
            break;
        case YELLOW:
            current_light->state = GREEN;
            current_light->duration = 30;
            break;
        case GREEN:
            current_light->state = RED;
            current_light->duration = 30;
            break;
        default:
            break;
    }

    // Update the current light index
    controller->current_light = (controller->current_light + 1) % controller->num_lights;
}

// Print the traffic light controller state
void print_traffic_light_controller(struct TrafficLightController* controller) {
    printf("Traffic Light Controller\n");
    for (int i = 0; i < controller->num_lights; i++) {
        printf("  Light %d: %s (%d)\n", i, controller->lights[i].name, controller->lights[i].state);
    }
    printf("Current Light: %d\n", controller->current_light);
}

// Main function
int main() {
    // Define the traffic light controller
    struct TrafficLightController controller = {
        .num_lights = 3,
        .lights = (struct TrafficLight[]) {
            {
                .name = "Light 1",
                .state = RED,
                .duration = 30
            },
            {
                .name = "Light 2",
                .state = RED,
                .duration = 30
            },
            {
                .name = "Light 3",
                .state = RED,
                .duration = 30
            }
        }
    };

    // Initialize the traffic light controller
    init_traffic_light_controller(&controller);

    // Update the traffic light controller
    update_traffic_light_controller(&controller);

    // Print the traffic light controller state
    print_traffic_light_controller(&controller);

    return 0;
}