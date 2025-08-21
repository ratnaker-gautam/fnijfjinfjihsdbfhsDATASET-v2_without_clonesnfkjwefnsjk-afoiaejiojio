//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Maintains the state of the smart home devices
typedef struct {
    bool light_on;
    bool fan_on;
    bool ac_on;
    int temperature;
} smart_home_state;

// Function prototypes for smart home device control functions
void turn_on_light(smart_home_state *state);
void turn_off_light(smart_home_state *state);
void turn_on_fan(smart_home_state *state);
void turn_off_fan(smart_home_state *state);
void turn_on_ac(smart_home_state *state, int temperature);
void turn_off_ac(smart_home_state *state);
void adjust_temperature(smart_home_state *state, int delta);

// Function to turn on the light
void turn_on_light(smart_home_state *state) {
    state->light_on = true;
    printf("Light turned on.\n");
}

// Function to turn off the light
void turn_off_light(smart_home_state *state) {
    state->light_on = false;
    printf("Light turned off.\n");
}

// Function to turn on the fan
void turn_on_fan(smart_home_state *state) {
    state->fan_on = true;
    printf("Fan turned on.\n");
}

// Function to turn off the fan
void turn_off_fan(smart_home_state *state) {
    state->fan_on = false;
    printf("Fan turned off.\n");
}

// Function to turn on the AC
void turn_on_ac(smart_home_state *state, int temperature) {
    state->ac_on = true;
    state->temperature = temperature;
    printf("AC turned on.\n");
}

// Function to turn off the AC
void turn_off_ac(smart_home_state *state) {
    state->ac_on = false;
    printf("AC turned off.\n");
}

// Function to adjust the AC temperature
void adjust_temperature(smart_home_state *state, int delta) {
    state->temperature += delta;
    printf("AC temperature adjusted to %d.\n", state->temperature);
}

// Main program entry point
int main() {
    // Initialize the smart home state
    smart_home_state state = {
        .light_on = false,
        .fan_on = false,
        .ac_on = false,
        .temperature = 25
    };

    // Get user input
    int choice;
    while (true) {
        printf("Choose an option:\n");
        printf("1. Turn on the light\n");
        printf("2. Turn off the light\n");
        printf("3. Turn on the fan\n");
        printf("4. Turn off the fan\n");
        printf("5. Turn on the AC\n");
        printf("6. Turn off the AC\n");
        printf("7. Adjust the AC temperature\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                turn_on_light(&state);
                break;
            case 2:
                turn_off_light(&state);
                break;
            case 3:
                turn_on_fan(&state);
                break;
            case 4:
                turn_off_fan(&state);
                break;
            case 5:
                int temperature;
                printf("Enter the desired temperature: ");
                scanf("%d", &temperature);
                turn_on_ac(&state, temperature);
                break;
            case 6:
                turn_off_ac(&state);
                break;
            case 7:
                int delta;
                printf("Enter the temperature change: ");
                scanf("%d", &delta);
                adjust_temperature(&state, delta);
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice. Please enter a valid option.");
        }
    }

    return 0;
}