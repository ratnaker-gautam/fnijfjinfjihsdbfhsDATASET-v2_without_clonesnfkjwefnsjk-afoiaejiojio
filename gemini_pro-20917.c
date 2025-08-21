//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Enums to define the traffic light states
enum state {RED, YELLOW, GREEN, BLINK_YELLOW};

// Function to print the current traffic light state
void print_state(enum state state) {
    switch (state) {
        case RED:
            printf("The traffic light is RED.\n");
            break;
        case YELLOW:
            printf("The traffic light is YELLOW.\n");
            break;
        case GREEN:
            printf("The traffic light is GREEN.\n");
            break;
        case BLINK_YELLOW:
            printf("The traffic light is BLINKING YELLOW.\n");
            break;
    }
}

// Function to simulate the traffic light controller
void traffic_light_controller() {
    // Initialize the current state to RED
    enum state state = RED;

    // Main loop of the controller
    while (true) {
        // Print the current state of the traffic light
        print_state(state);

        // Implement the state machine for the traffic light controller
        switch (state) {
            case RED:
                // Stay in the RED state for a random amount of time between 2 and 5 seconds
                sleep(rand() % 4 + 2);
                
                // Transition to the YELLOW state
                state = YELLOW;
                break;
            case YELLOW:
                // Stay in the YELLOW state for 1 second
                sleep(1);
                
                // Transition to the GREEN state
                state = GREEN;
                break;
            case GREEN:
                // Stay in the GREEN state for a random amount of time between 5 and 10 seconds
                sleep(rand() % 6 + 5);
                
                // Transition to the BLINK_YELLOW state
                state = BLINK_YELLOW;
                break;
            case BLINK_YELLOW:
                // Blink the yellow light for 1 second on and 1 second off
                for (int i = 0; i < 5; i++) {
                    print_state(state);
                    sleep(1);
                    printf("The traffic light is OFF.\n");
                    sleep(1);
                }
                
                // Transition back to the RED state
                state = RED;
                break;
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Start the traffic light controller
    traffic_light_controller();

    return 0;
}