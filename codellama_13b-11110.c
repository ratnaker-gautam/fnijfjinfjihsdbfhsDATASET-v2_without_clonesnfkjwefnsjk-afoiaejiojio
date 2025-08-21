//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
// Traffic Light Controller in a Futuristic Style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the traffic light colors
enum { RED, YELLOW, GREEN };

// Define the traffic light struct
struct TrafficLight {
    int color;
    int delay;
};

// Define the traffic light controller struct
struct TrafficLightController {
    struct TrafficLight lights[4];
    int numLights;
};

// Initialize the traffic light controller
void initTrafficLightController(struct TrafficLightController *ctl) {
    ctl->numLights = 4;
    ctl->lights[0].color = RED;
    ctl->lights[0].delay = 10;
    ctl->lights[1].color = YELLOW;
    ctl->lights[1].delay = 5;
    ctl->lights[2].color = GREEN;
    ctl->lights[2].delay = 10;
    ctl->lights[3].color = RED;
    ctl->lights[3].delay = 15;
}

// Update the traffic light colors
void updateTrafficLightColors(struct TrafficLightController *ctl) {
    for (int i = 0; i < ctl->numLights; i++) {
        if (ctl->lights[i].color == RED) {
            ctl->lights[i].color = YELLOW;
        } else if (ctl->lights[i].color == YELLOW) {
            ctl->lights[i].color = GREEN;
        } else if (ctl->lights[i].color == GREEN) {
            ctl->lights[i].color = RED;
        }
    }
}

// Update the traffic light delays
void updateTrafficLightDelays(struct TrafficLightController *ctl) {
    for (int i = 0; i < ctl->numLights; i++) {
        if (ctl->lights[i].delay < 10) {
            ctl->lights[i].delay += 1;
        } else if (ctl->lights[i].delay > 10) {
            ctl->lights[i].delay -= 1;
        }
    }
}

// Print the traffic light colors and delays
void printTrafficLightColorsAndDelays(struct TrafficLightController *ctl) {
    for (int i = 0; i < ctl->numLights; i++) {
        printf("%d: %d\n", ctl->lights[i].color, ctl->lights[i].delay);
    }
}

// Main function
int main() {
    // Initialize the traffic light controller
    struct TrafficLightController ctl;
    initTrafficLightController(&ctl);

    // Update the traffic light colors and delays
    updateTrafficLightColors(&ctl);
    updateTrafficLightDelays(&ctl);

    // Print the traffic light colors and delays
    printTrafficLightColorsAndDelays(&ctl);

    return 0;
}