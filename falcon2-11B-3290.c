//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: retro
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int main() {
    // Create a struct for the traffic light
    struct TrafficLight {
        int red;
        int yellow;
        int green;
    };
    
    // Create an instance of the traffic light
    struct TrafficLight trafficLight = {0, 5, 10};
    
    // Print the current state of the traffic light
    printf("Current State: %d - %d - %d\n", trafficLight.red, trafficLight.yellow, trafficLight.green);
    
    // Update the state of the traffic light
    if (trafficLight.red == 0) {
        if (trafficLight.green == 10) {
            trafficLight.red = 5;
            trafficLight.green = 0;
        } else if (trafficLight.green == 5) {
            trafficLight.red = 0;
            trafficLight.green = 5;
        }
    } else if (trafficLight.red == 5) {
        if (trafficLight.green == 0) {
            trafficLight.red = 10;
            trafficLight.green = 5;
        } else if (trafficLight.green == 5) {
            trafficLight.red = 0;
            trafficLight.green = 10;
        }
    } else if (trafficLight.red == 10) {
        if (trafficLight.green == 5) {
            trafficLight.red = 0;
            trafficLight.green = 10;
        } else if (trafficLight.green == 0) {
            trafficLight.red = 5;
            trafficLight.green = 5;
        }
    }
    
    // Print the updated state of the traffic light
    printf("Updated State: %d - %d - %d\n", trafficLight.red, trafficLight.yellow, trafficLight.green);
    
    return 0;
}