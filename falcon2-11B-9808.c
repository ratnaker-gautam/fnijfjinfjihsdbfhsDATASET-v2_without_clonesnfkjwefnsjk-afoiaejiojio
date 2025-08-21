//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdbool.h>

// Traffic lights structure
typedef struct {
    bool red;
    bool yellow;
    bool green;
} TrafficLight;

// Controller structure
typedef struct {
    bool state;
    TrafficLight lights[3];
} TrafficController;

// Set light function
void set_light(TrafficController *controller, int light, bool state) {
    switch (light) {
        case 0:
            controller->lights[light].red = state;
            break;
        case 1:
            controller->lights[light].yellow = state;
            break;
        case 2:
            controller->lights[light].green = state;
            break;
    }
}

// Set controller state function
void set_state(TrafficController *controller, bool state) {
    switch (state) {
        case true:
            set_light(controller, 0, false);
            set_light(controller, 1, false);
            set_light(controller, 2, true);
            break;
        case false:
            set_light(controller, 0, true);
            set_light(controller, 1, true);
            set_light(controller, 2, false);
            break;
    }
}

// Main function
int main() {
    TrafficController controller;
    set_state(&controller, false);

    while (true) {
        set_state(&controller, true);
        printf("Green light\n");
        fflush(stdout);

        set_state(&controller, false);
        printf("Red light\n");
        fflush(stdout);

        set_state(&controller, true);
        printf("Yellow light\n");
        fflush(stdout);
    }

    return 0;
}