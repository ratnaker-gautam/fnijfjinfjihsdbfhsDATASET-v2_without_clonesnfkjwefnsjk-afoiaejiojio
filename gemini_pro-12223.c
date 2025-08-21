//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: multivariable
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights in the smart home
#define MAX_LIGHTS 10

// Define the different light states
typedef enum {
    LIGHT_OFF,
    LIGHT_ON,
    LIGHT_DIMMED
} light_state_t;

// Define the different light commands
typedef enum {
    LIGHT_COMMAND_ON,
    LIGHT_COMMAND_OFF,
    LIGHT_COMMAND_DIM,
    LIGHT_COMMAND_BRIGHTEN
} light_command_t;

// Define the smart home light control system
typedef struct {
    // The number of lights in the smart home
    int num_lights;

    // The current state of each light
    light_state_t light_states[MAX_LIGHTS];
} smart_home_light_control_system_t;

// Create a new smart home light control system
smart_home_light_control_system_t *smart_home_light_control_system_new() {
    smart_home_light_control_system_t *system = malloc(sizeof(smart_home_light_control_system_t));
    if (system == NULL) {
        return NULL;
    }

    system->num_lights = 0;
    for (int i = 0; i < MAX_LIGHTS; i++) {
        system->light_states[i] = LIGHT_OFF;
    }

    return system;
}

// Destroy a smart home light control system
void smart_home_light_control_system_destroy(smart_home_light_control_system_t *system) {
    if (system == NULL) {
        return;
    }

    free(system);
}

// Add a light to the smart home light control system
void smart_home_light_control_system_add_light(smart_home_light_control_system_t *system, int light_id) {
    if (system == NULL || light_id < 0 || light_id >= MAX_LIGHTS) {
        return;
    }

    system->num_lights++;
    system->light_states[light_id] = LIGHT_OFF;
}

// Remove a light from the smart home light control system
void smart_home_light_control_system_remove_light(smart_home_light_control_system_t *system, int light_id) {
    if (system == NULL || light_id < 0 || light_id >= MAX_LIGHTS) {
        return;
    }

    system->num_lights--;
    system->light_states[light_id] = LIGHT_OFF;
}

// Turn on a light in the smart home light control system
void smart_home_light_control_system_turn_on_light(smart_home_light_control_system_t *system, int light_id) {
    if (system == NULL || light_id < 0 || light_id >= MAX_LIGHTS) {
        return;
    }

    system->light_states[light_id] = LIGHT_ON;
}

// Turn off a light in the smart home light control system
void smart_home_light_control_system_turn_off_light(smart_home_light_control_system_t *system, int light_id) {
    if (system == NULL || light_id < 0 || light_id >= MAX_LIGHTS) {
        return;
    }

    system->light_states[light_id] = LIGHT_OFF;
}

// Dim a light in the smart home light control system
void smart_home_light_control_system_dim_light(smart_home_light_control_system_t *system, int light_id) {
    if (system == NULL || light_id < 0 || light_id >= MAX_LIGHTS) {
        return;
    }

    system->light_states[light_id] = LIGHT_DIMMED;
}

// Brighten a light in the smart home light control system
void smart_home_light_control_system_brighten_light(smart_home_light_control_system_t *system, int light_id) {
    if (system == NULL || light_id < 0 || light_id >= MAX_LIGHTS) {
        return;
    }

    if (system->light_states[light_id] == LIGHT_DIMMED) {
        system->light_states[light_id] = LIGHT_ON;
    }
}

// Get the state of a light in the smart home light control system
light_state_t smart_home_light_control_system_get_light_state(smart_home_light_control_system_t *system, int light_id) {
    if (system == NULL || light_id < 0 || light_id >= MAX_LIGHTS) {
        return LIGHT_OFF;
    }

    return system->light_states[light_id];
}

// Print the state of all the lights in the smart home light control system
void smart_home_light_control_system_print_state(smart_home_light_control_system_t *system) {
    if (system == NULL) {
        return;
    }

    for (int i = 0; i < system->num_lights; i++) {
        printf("Light %d: ", i);
        switch (system->light_states[i]) {
            case LIGHT_OFF:
                printf("OFF\n");
                break;
            case LIGHT_ON:
                printf("ON\n");
                break;
            case LIGHT_DIMMED:
                printf("DIMMED\n");
                break;
        }
    }
}

// Main function
int main() {
    // Create a new smart home light control system
    smart_home_light_control_system_t *system = smart_home_light_control_system_new();
    if (system == NULL) {
        return EXIT_FAILURE;
    }

    // Add some lights to the system
    smart_home_light_control_system_add_light(system, 0);
    smart_home_light_control_system_add_light(system, 1);
    smart_home_light_control_system_add_light(system, 2);

    // Turn on some lights
    smart_home_light_control_system_turn_on_light(system, 0);
    smart_home_light_control_system_turn_on_light(system, 2);

    // Dim a light
    smart_home_light_control_system_dim_light(system, 1);

    // Print the state of all the lights
    smart_home_light_control_system_print_state(system);

    // Destroy the smart home light control system
    smart_home_light_control_system_destroy(system);

    return EXIT_SUCCESS;
}