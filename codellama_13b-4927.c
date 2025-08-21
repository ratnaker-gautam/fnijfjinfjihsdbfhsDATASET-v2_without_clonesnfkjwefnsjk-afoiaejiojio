//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
// Traffic Light Controller Example Program

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define the traffic light states
enum light_state {
    RED,
    YELLOW,
    GREEN
};

// Define the traffic light struct
struct traffic_light {
    enum light_state state;
    int duration;
};

// Define the traffic light controller struct
struct traffic_light_controller {
    struct traffic_light light;
    int interval;
};

// Define the traffic light controller function
void traffic_light_controller(struct traffic_light_controller *ctl) {
    // Check if the light is in the red state
    if (ctl->light.state == RED) {
        // Set the light to yellow
        ctl->light.state = YELLOW;
        // Wait for the yellow duration
        usleep(ctl->light.duration * 1000);
        // Set the light to green
        ctl->light.state = GREEN;
    }
    // Check if the light is in the yellow state
    else if (ctl->light.state == YELLOW) {
        // Set the light to red
        ctl->light.state = RED;
        // Wait for the red duration
        usleep(ctl->light.duration * 1000);
        // Set the light to green
        ctl->light.state = GREEN;
    }
    // Check if the light is in the green state
    else if (ctl->light.state == GREEN) {
        // Set the light to red
        ctl->light.state = RED;
    }
}

// Define the main function
int main(void) {
    // Define the traffic light controller
    struct traffic_light_controller ctl = {
        .light = {
            .state = RED,
            .duration = 5
        },
        .interval = 10
    };

    // Loop forever
    while (1) {
        // Call the traffic light controller function
        traffic_light_controller(&ctl);
        // Sleep for the interval duration
        usleep(ctl.interval * 1000);
    }

    return 0;
}