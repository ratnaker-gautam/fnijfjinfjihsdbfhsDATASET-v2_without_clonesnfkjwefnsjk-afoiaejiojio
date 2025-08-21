//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: immersive
// Journey to the Emerald City: A Traffic Light Simulation

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The Emerald City, where cars flow like the Emerald River
#define EMERALD_CITY 0

// The Yellow Brick Road, a treacherous intersection
#define YELLOW_BRICK_ROAD 1

// The Wicked Witch's Castle, where patience is tested
#define WICKED_WITCH_CASTLE 2

// The Land of Oz, where traffic flows freely
#define LAND_OF_OZ 3

// The citizens of Oz, eager to reach their destinations
typedef enum { CAR, PEDESTRIAN, BIKE, FLYING_MONKEY } Traveler;

// The state of the traffic lights, a constant glow
typedef enum { RED, YELLOW, GREEN } LightState;

// The traffic light controller, a wise and benevolent guide
struct TrafficLightController {
    LightState lights[4];  // The state of each light (North, South, East, West)
    int timers[4];       // Timers for each light to change state
    int duration;        // Duration of each light state
};

// Initialize the traffic light controller
void initController(struct TrafficLightController *controller) {
    // Set initial light states to red
    for (int i = 0; i < 4; i++) {
        controller->lights[i] = RED;
    }

    // Set initial timer values
    controller->timers[0] = 0;  // North-South (Emerald City)
    controller->timers[1] = 0;  // East-West (Yellow Brick Road)
    controller->timers[2] = 0;  // North-South (Wicked Witch's Castle)
    controller->timers[3] = 0;  // East-West (Land of Oz)

    // Set duration of each light state (in seconds)
    controller->duration = 10;
}

// Update the traffic light controller, letting time flow
void updateController(struct TrafficLightController *controller) {
    // Increment timers for each light
    for (int i = 0; i < 4; i++) {
        controller->timers[i]++;
    }

    // Check if any timers have reached the duration
    for (int i = 0; i < 4; i++) {
        if (controller->timers[i] >= controller->duration) {
            // Change the light state
            switch (controller->lights[i]) {
                case RED:
                    controller->lights[i] = GREEN;
                    break;
                case YELLOW:
                    controller->lights[i] = RED;
                    break;
                case GREEN:
                    controller->lights[i] = YELLOW;
                    break;
            }

            // Reset the timer
            controller->timers[i] = 0;
        }
    }
}

// Display the traffic light states, illuminating the cityscape
void displayLights(const struct TrafficLightController *controller) {
    printf("Current Traffic Light States:\n");
    printf("  Emerald City (North-South): %s\n", controller->lights[0] == GREEN ? "GREEN" : "RED");
    printf("  Yellow Brick Road (East-West): %s\n", controller->lights[1] == GREEN ? "GREEN" : "RED");
    printf("  Wicked Witch's Castle (North-South): %s\n", controller->lights[2] == GREEN ? "GREEN" : "RED");
    printf("  Land of Oz (East-West): %s\n", controller->lights[3] == GREEN ? "GREEN" : "RED");
}

// The main function, where the journey begins
int main() {
    // Create the traffic light controller
    struct TrafficLightController controller;
    initController(&controller);

    // Start the simulation
    while (1) {
        // Update the traffic light controller
        updateController(&controller);

        // Display the traffic light states
        displayLights(&controller);

        // Sleep for a while, letting time pass
        sleep(1);
    }

    return 0;
}