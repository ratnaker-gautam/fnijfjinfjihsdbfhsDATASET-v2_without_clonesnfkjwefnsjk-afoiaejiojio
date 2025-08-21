//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time intervals for each light
#define RED_LIGHT_INTERVAL 5
#define YELLOW_LIGHT_INTERVAL 3
#define GREEN_LIGHT_INTERVAL 7

// Define the traffic light colors
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Define the traffic light status
#define RED_LIGHT_STATUS "Red light is on."
#define YELLOW_LIGHT_STATUS "Yellow light is on."
#define GREEN_LIGHT_STATUS "Green light is on."

// Define the traffic light status messages
char *traffic_light_status_messages[] = {
    RED_LIGHT_STATUS,
    YELLOW_LIGHT_STATUS,
    GREEN_LIGHT_STATUS
};

// Define the traffic light functions
void red_light_on() {
    printf("The red light is on.\n");
}

void yellow_light_on() {
    printf("The yellow light is on.\n");
}

void green_light_on() {
    printf("The green light is on.\n");
}

// Define the main function
int main() {
    int light_status = RED_LIGHT;
    int light_interval;

    // Initialize the random number generator
    srand(time(NULL));

    // Loop until the user decides to quit
    while (1) {
        // Get the light interval
        light_interval = rand() % 10 + 1;

        // Print the current light status
        printf("Current light status: %s\n", traffic_light_status_messages[light_status]);

        // Wait for the light interval
        sleep(light_interval);

        // Change the light status
        light_status = (light_status + 1) % 3;
    }

    return 0;
}