//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: grateful
// Welcome home, weary traveler! Allow me to take care of your abode while you rest.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// An enumeration to represent the various states of our home automation system.
typedef enum {
    HOME_MODE,            // When you're home and want to relax.
    AWAY_MODE,           // When you're out and about, and want your home protected.
    SLEEP_MODE,          // When you're tucked in for the night and want to conserve energy.
    VACATION_MODE        // When you're away for an extended period and want to keep an eye on things.
} home_mode_t;

// A structure to hold the current state of our home automation system.
typedef struct {
    home_mode_t mode;                  // The current mode of the system.
    int temperature;                   // The current temperature in degrees Celsius.
    int humidity;                      // The current humidity level in percent.
    int light_level;                   // The current light level in lux.
    int motion_detected;               // A flag indicating whether motion has been detected.
    int door_open;                     // A flag indicating whether a door has been opened.
    int window_open;                   // A flag indicating whether a window has been opened.
} home_state_t;

// A function to set the mode of the home automation system.
void set_mode(home_state_t *state, home_mode_t mode) {
    state->mode = mode;

    // Adjust the settings of the system based on the new mode.
    switch (mode) {
        case HOME_MODE:
            state->temperature = 22;
            state->humidity = 50;
            state->light_level = 500;
            break;
        case AWAY_MODE:
            state->temperature = 18;
            state->humidity = 40;
            state->light_level = 100;
            break;
        case SLEEP_MODE:
            state->temperature = 16;
            state->humidity = 30;
            state->light_level = 0;
            break;
        case VACATION_MODE:
            state->temperature = 12;
            state->humidity = 20;
            state->light_level = 0;
            break;
    }
}

// A function to simulate the passage of time and update the state of the home automation system accordingly.
void update_state(home_state_t *state) {
    // Randomly adjust the temperature, humidity, and light level.
    state->temperature += rand() % 3 - 1;
    state->humidity += rand() % 3 - 1;
    state->light_level += rand() % 20 - 10;

    // Randomly simulate motion being detected.
    state->motion_detected = rand() % 2;

    // Randomly simulate a door or window being opened.
    state->door_open = rand() % 2;
    state->window_open = rand() % 2;
}

// A function to print the current state of the home automation system.
void print_state(home_state_t *state) {
    printf("Current mode: %s\n", state->mode == HOME_MODE ? "Home" : state->mode == AWAY_MODE ? "Away" : state->mode == SLEEP_MODE ? "Sleep" : "Vacation");
    printf("Current temperature: %d degrees Celsius\n", state->temperature);
    printf("Current humidity: %d percent\n", state->humidity);
    printf("Current light level: %d lux\n", state->light_level);
    printf("Motion detected: %s\n", state->motion_detected ? "Yes" : "No");
    printf("Door open: %s\n", state->door_open ? "Yes" : "No");
    printf("Window open: %s\n", state->window_open ? "Yes" : "No");
}

// The main function of our program.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Create a home state object and initialize it to home mode.
    home_state_t state;
    set_mode(&state, HOME_MODE);

    // Run the main loop of our program.
    while (1) {
        // Update the state of the home automation system.
        update_state(&state);

        // Print the current state of the home automation system.
        print_state(&state);

        // Wait for a few seconds before updating the state again.
        sleep(5);
    }

    return 0;
}