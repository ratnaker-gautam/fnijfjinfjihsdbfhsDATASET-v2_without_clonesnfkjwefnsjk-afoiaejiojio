//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of lights in the smart home
#define MAX_LIGHTS 10

// Define the different states a light can be in
enum light_state {
    LIGHT_OFF,
    LIGHT_ON,
    LIGHT_DIM
};

// Define the structure of a light
struct light {
    char name[20];
    enum light_state state;
    int brightness;
};

// Define the smart home as an array of lights
struct light smart_home[MAX_LIGHTS];

// Function to initialize the smart home
void init_smart_home() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(smart_home[i].name, "Light ");
        smart_home[i].name[6] = '0' + i;
        smart_home[i].state = LIGHT_OFF;
        smart_home[i].brightness = 0;
    }
}

// Function to print the status of the smart home
void print_smart_home_status() {
    printf("Smart Home Status:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("Light %d: ", i);
        switch (smart_home[i].state) {
            case LIGHT_OFF:
                printf("Off\n");
                break;
            case LIGHT_ON:
                printf("On\n");
                break;
            case LIGHT_DIM:
                printf("Dimmed to %d%% brightness\n", smart_home[i].brightness);
                break;
        }
    }
}

// Function to turn on a light
void turn_on_light(int light_number) {
    if (light_number >= 0 && light_number < MAX_LIGHTS) {
        smart_home[light_number].state = LIGHT_ON;
        printf("Light %d turned on\n", light_number);
    } else {
        printf("Invalid light number\n");
    }
}

// Function to turn off a light
void turn_off_light(int light_number) {
    if (light_number >= 0 && light_number < MAX_LIGHTS) {
        smart_home[light_number].state = LIGHT_OFF;
        printf("Light %d turned off\n", light_number);
    } else {
        printf("Invalid light number\n");
    }
}

// Function to dim a light
void dim_light(int light_number, int brightness) {
    if (light_number >= 0 && light_number < MAX_LIGHTS && brightness >= 0 && brightness <= 100) {
        smart_home[light_number].state = LIGHT_DIM;
        smart_home[light_number].brightness = brightness;
        printf("Light %d dimmed to %d%% brightness\n", light_number, brightness);
    } else {
        printf("Invalid light number or brightness level\n");
    }
}

// Main function
int main() {
    // Initialize the smart home
    init_smart_home();

    // Print the initial status of the smart home
    print_smart_home_status();

    // Turn on light 1
    turn_on_light(1);

    // Dim light 3 to 50% brightness
    dim_light(3, 50);

    // Turn off light 0
    turn_off_light(0);

    // Print the updated status of the smart home
    print_smart_home_status();

    return 0;
}