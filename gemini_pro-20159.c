//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Function to simulate the traffic light
void traffic_light(int state) {
    switch (state) {
        case RED:
            printf("Red light is on\n");
            break;
        case YELLOW:
            printf("Yellow light is on\n");
            break;
        case GREEN:
            printf("Green light is on\n");
            break;
    }
}

// Main function
int main() {
    // Initialize the traffic light state
    int state = RED;

    // Loop forever
    while (1) {
        // Display the current traffic light state
        traffic_light(state);

        // Wait for 1 second
        sleep(1);

        // Change the traffic light state
        switch (state) {
            case RED:
                state = GREEN;
                break;
            case GREEN:
                state = YELLOW;
                break;
            case YELLOW:
                state = RED;
                break;
        }
    }

    return 0;
}