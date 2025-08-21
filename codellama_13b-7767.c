//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: active
/*
 * Traffic Light Controller Example Program
 *
 * This program demonstrates how to control a traffic light using a
 * simple state machine. The traffic light has three states: green,
 * yellow, and red. The state machine transitions between these
 * states based on a timer and a button input.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Define the state machine states
enum {
    STATE_GREEN,
    STATE_YELLOW,
    STATE_RED
};

// Define the state machine
struct traffic_light_state {
    uint8_t state;
    uint32_t timer;
};

// Define the button input
uint8_t button_input = 0;

// Define the LED outputs
uint8_t green_led = 0;
uint8_t yellow_led = 0;
uint8_t red_led = 0;

// Define the timer period
uint32_t timer_period = 1000; // 1 second

// Define the state machine functions
void state_green(struct traffic_light_state *state) {
    green_led = 1;
    yellow_led = 0;
    red_led = 0;
    state->state = STATE_YELLOW;
    state->timer = timer_period;
}

void state_yellow(struct traffic_light_state *state) {
    green_led = 0;
    yellow_led = 1;
    red_led = 0;
    state->state = STATE_RED;
    state->timer = timer_period;
}

void state_red(struct traffic_light_state *state) {
    green_led = 0;
    yellow_led = 0;
    red_led = 1;
    state->state = STATE_GREEN;
    state->timer = timer_period;
}

// Define the main function
int main(void) {
    // Initialize the state machine
    struct traffic_light_state state;
    state.state = STATE_GREEN;
    state.timer = 0;

    // Loop forever
    while (1) {
        // Check the button input
        if (button_input == 1) {
            state.state = STATE_GREEN;
            state.timer = 0;
        }

        // Update the state machine
        switch (state.state) {
            case STATE_GREEN:
                state_green(&state);
                break;
            case STATE_YELLOW:
                state_yellow(&state);
                break;
            case STATE_RED:
                state_red(&state);
                break;
        }

        // Update the timer
        state.timer -= 1;

        // Check if the timer has expired
        if (state.timer == 0) {
            state.state = (state.state + 1) % 3;
            state.timer = timer_period;
        }
    }

    return 0;
}