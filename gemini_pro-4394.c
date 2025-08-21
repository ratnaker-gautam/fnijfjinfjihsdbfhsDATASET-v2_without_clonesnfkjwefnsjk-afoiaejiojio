//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the light states
typedef enum {
    LIGHT_OFF,
    LIGHT_ON
} light_state_t;

// Define the light struct
typedef struct {
    uint8_t id;
    light_state_t state;
} light_t;

// Define the smart home struct
typedef struct {
    light_t lights[MAX_LIGHTS];
    uint8_t num_lights;
} smart_home_t;

// Create a new smart home
smart_home_t* smart_home_new() {
    smart_home_t* smart_home = malloc(sizeof(smart_home_t));
    if (smart_home == NULL) {
        return NULL;
    }

    // Initialize the smart home
    smart_home->num_lights = 0;
    for (uint8_t i = 0; i < MAX_LIGHTS; i++) {
        smart_home->lights[i].id = i;
        smart_home->lights[i].state = LIGHT_OFF;
    }

    return smart_home;
}

// Free the smart home
void smart_home_free(smart_home_t* smart_home) {
    if (smart_home != NULL) {
        free(smart_home);
    }
}

// Add a light to the smart home
bool smart_home_add_light(smart_home_t* smart_home, uint8_t id) {
    if (smart_home == NULL || id >= MAX_LIGHTS) {
        return false;
    }

    // Check if the light already exists
    for (uint8_t i = 0; i < smart_home->num_lights; i++) {
        if (smart_home->lights[i].id == id) {
            return false;
        }
    }

    // Add the light to the smart home
    smart_home->lights[smart_home->num_lights].id = id;
    smart_home->lights[smart_home->num_lights].state = LIGHT_OFF;
    smart_home->num_lights++;

    return true;
}

// Remove a light from the smart home
bool smart_home_remove_light(smart_home_t* smart_home, uint8_t id) {
    if (smart_home == NULL || id >= MAX_LIGHTS) {
        return false;
    }

    // Find the light in the smart home
    uint8_t i;
    for (i = 0; i < smart_home->num_lights; i++) {
        if (smart_home->lights[i].id == id) {
            break;
        }
    }

    // If the light was not found, return false
    if (i == smart_home->num_lights) {
        return false;
    }

    // Remove the light from the smart home
    for (; i < smart_home->num_lights - 1; i++) {
        smart_home->lights[i] = smart_home->lights[i + 1];
    }
    smart_home->num_lights--;

    return true;
}

// Turn on a light in the smart home
bool smart_home_turn_on_light(smart_home_t* smart_home, uint8_t id) {
    if (smart_home == NULL || id >= MAX_LIGHTS) {
        return false;
    }

    // Find the light in the smart home
    uint8_t i;
    for (i = 0; i < smart_home->num_lights; i++) {
        if (smart_home->lights[i].id == id) {
            break;
        }
    }

    // If the light was not found, return false
    if (i == smart_home->num_lights) {
        return false;
    }

    // Turn on the light
    smart_home->lights[i].state = LIGHT_ON;

    return true;
}

// Turn off a light in the smart home
bool smart_home_turn_off_light(smart_home_t* smart_home, uint8_t id) {
    if (smart_home == NULL || id >= MAX_LIGHTS) {
        return false;
    }

    // Find the light in the smart home
    uint8_t i;
    for (i = 0; i < smart_home->num_lights; i++) {
        if (smart_home->lights[i].id == id) {
            break;
        }
    }

    // If the light was not found, return false
    if (i == smart_home->num_lights) {
        return false;
    }

    // Turn off the light
    smart_home->lights[i].state = LIGHT_OFF;

    return true;
}

// Print the state of the smart home
void smart_home_print(smart_home_t* smart_home) {
    if (smart_home == NULL) {
        return;
    }

    printf("Smart Home:\n");
    for (uint8_t i = 0; i < smart_home->num_lights; i++) {
        printf("  Light %d: %s\n", smart_home->lights[i].id, smart_home->lights[i].state == LIGHT_ON ? "ON" : "OFF");
    }
}

// Main function
int main() {
    // Create a new smart home
    smart_home_t* smart_home = smart_home_new();
    if (smart_home == NULL) {
        return EXIT_FAILURE;
    }

    // Add some lights to the smart home
    smart_home_add_light(smart_home, 0);
    smart_home_add_light(smart_home, 1);
    smart_home_add_light(smart_home, 2);

    // Print the state of the smart home
    smart_home_print(smart_home);

    // Turn on some lights in the smart home
    smart_home_turn_on_light(smart_home, 0);
    smart_home_turn_on_light(smart_home, 2);

    // Print the state of the smart home
    smart_home_print(smart_home);

    // Turn off some lights in the smart home
    smart_home_turn_off_light(smart_home, 1);
    smart_home_turn_off_light(smart_home, 2);

    // Print the state of the smart home
    smart_home_print(smart_home);

    // Remove a light from the smart home
    smart_home_remove_light(smart_home, 1);

    // Print the state of the smart home
    smart_home_print(smart_home);

    // Free the smart home
    smart_home_free(smart_home);

    return EXIT_SUCCESS;
}