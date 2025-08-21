//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>

// Define colors for the traffic lights
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define a structure to hold traffic light state
typedef struct {
    int color;
    bool isOn;
} TrafficLight;

// Define the colors and states of traffic lights
TrafficLight trafficLight1 = {RED, false};
TrafficLight trafficLight2 = {GREEN, false};
TrafficLight trafficLight3 = {YELLOW, false};

// Define a function to cycle through the colors of the traffic lights
void cycleTrafficLights() {
    int i;

    // Set the traffic lights to the first color
    trafficLight1.color = RED;
    trafficLight2.color = GREEN;
    trafficLight3.color = YELLOW;

    // Cycle through the colors
    for (i = 0; i < 3; i++) {
        // Turn on the current color
        trafficLight1.isOn = true;
        trafficLight2.isOn = true;
        trafficLight3.isOn = true;

        // Sleep for a random amount of time to simulate traffic
        sleep(rand() % 10);

        // Turn off the current color
        trafficLight1.isOn = false;
        trafficLight2.isOn = false;
        trafficLight3.isOn = false;

        // Cycle to the next color
        trafficLight1.color = (trafficLight1.color + 1) % 3;
        trafficLight2.color = (trafficLight2.color + 1) % 3;
        trafficLight3.color = (trafficLight3.color + 1) % 3;
    }
}

int main() {
    while (true) {
        // Cycle through the traffic lights
        cycleTrafficLights();

        // Sleep for a random amount of time to simulate traffic
        sleep(rand() % 10);
    }

    return 0;
}