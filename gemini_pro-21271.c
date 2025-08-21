//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// The number of seconds that each light stays on.
#define LIGHT_DURATION 10

// The sequence of lights that will be displayed.
enum light_sequence {
    RED,
    YELLOW,
    GREEN
};

// The current state of the traffic light.
enum light_state {
    OFF,
    ON
};

// The function that handles the traffic light.
void handle_traffic_light(enum light_sequence *sequence, enum light_state *state) {
    // Switch between the different states of the traffic light.
    switch (*state) {
        case OFF:
            // If the traffic light is off, turn it on.
            *state = ON;

            // Set the light sequence to the first light in the sequence.
            *sequence = RED;

            // Start the timer for the current light.
            alarm(LIGHT_DURATION);

            break;

        case ON:
            // If the traffic light is on, update the light sequence.
            switch (*sequence) {
                case RED:
                    // If the light is red, turn it yellow.
                    *sequence = YELLOW;

                    // Reset the timer for the current light.
                    alarm(LIGHT_DURATION);

                    break;

                case YELLOW:
                    // If the light is yellow, turn it green.
                    *sequence = GREEN;

                    // Reset the timer for the current light.
                    alarm(LIGHT_DURATION);

                    break;

                case GREEN:
                    // If the light is green, turn it red.
                    *sequence = RED;

                    // Reset the timer for the current light.
                    alarm(LIGHT_DURATION);

                    break;
            }

            break;
    }
}

// The main function.
int main(void) {
    // Initialize the traffic light sequence and state.
    enum light_sequence sequence = RED;
    enum light_state state = OFF;

    // Handle the traffic light.
    while (1) {
        handle_traffic_light(&sequence, &state);
    }

    return 0;
}