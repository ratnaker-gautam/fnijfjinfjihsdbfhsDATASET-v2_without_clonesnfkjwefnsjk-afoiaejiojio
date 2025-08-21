//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the maximum number of lights in the smart home
#define MAX_LIGHTS 10

// Define the different states of a light
typedef enum {
    LIGHT_OFF,
    LIGHT_ON,
    LIGHT_DIMMED
} light_state_t;

// Define the structure of a light
typedef struct {
    int id;
    char *name;
    light_state_t state;
} light_t;

// Define the smart home structure
typedef struct {
    light_t lights[MAX_LIGHTS];
    int num_lights;
} smart_home_t;

// Create a new smart home
smart_home_t *smart_home_new() {
    smart_home_t *smart_home = malloc(sizeof(smart_home_t));
    if (smart_home == NULL) {
        return NULL;
    }

    smart_home->num_lights = 0;

    return smart_home;
}

// Free the memory allocated for a smart home
void smart_home_free(smart_home_t *smart_home) {
    if (smart_home == NULL) {
        return;
    }

    for (int i = 0; i < smart_home->num_lights; i++) {
        free(smart_home->lights[i].name);
    }

    free(smart_home);
}

// Add a new light to the smart home
bool smart_home_add_light(smart_home_t *smart_home, int id, const char *name) {
    if (smart_home == NULL || smart_home->num_lights == MAX_LIGHTS) {
        return false;
    }

    light_t *light = &smart_home->lights[smart_home->num_lights];
    light->id = id;
    light->name = strdup(name);
    light->state = LIGHT_OFF;

    smart_home->num_lights++;

    return true;
}

// Get the light with the specified ID
light_t *smart_home_get_light(smart_home_t *smart_home, int id) {
    if (smart_home == NULL) {
        return NULL;
    }

    for (int i = 0; i < smart_home->num_lights; i++) {
        if (smart_home->lights[i].id == id) {
            return &smart_home->lights[i];
        }
    }

    return NULL;
}

// Turn on the specified light
bool smart_home_turn_on_light(smart_home_t *smart_home, int id) {
    light_t *light = smart_home_get_light(smart_home, id);
    if (light == NULL) {
        return false;
    }

    light->state = LIGHT_ON;

    return true;
}

// Turn off the specified light
bool smart_home_turn_off_light(smart_home_t *smart_home, int id) {
    light_t *light = smart_home_get_light(smart_home, id);
    if (light == NULL) {
        return false;
    }

    light->state = LIGHT_OFF;

    return true;
}

// Dim the specified light
bool smart_home_dim_light(smart_home_t *smart_home, int id) {
    light_t *light = smart_home_get_light(smart_home, id);
    if (light == NULL) {
        return false;
    }

    light->state = LIGHT_DIMMED;

    return true;
}

// Print the status of the smart home
void smart_home_print_status(smart_home_t *smart_home) {
    if (smart_home == NULL) {
        return;
    }

    for (int i = 0; i < smart_home->num_lights; i++) {
        light_t *light = &smart_home->lights[i];

        printf("Light %d (%s): ", light->id, light->name);

        switch (light->state) {
            case LIGHT_OFF:
                printf("Off\n");
                break;
            case LIGHT_ON:
                printf("On\n");
                break;
            case LIGHT_DIMMED:
                printf("Dimmed\n");
                break;
        }
    }
}

// Main function
int main() {
    // Create a new smart home
    smart_home_t *smart_home = smart_home_new();

    // Add some lights to the smart home
    smart_home_add_light(smart_home, 1, "Kitchen Light");
    smart_home_add_light(smart_home, 2, "Living Room Light");
    smart_home_add_light(smart_home, 3, "Bedroom Light");

    // Turn on the kitchen light
    smart_home_turn_on_light(smart_home, 1);

    // Dim the living room light
    smart_home_dim_light(smart_home, 2);

    // Turn off the bedroom light
    smart_home_turn_off_light(smart_home, 3);

    // Print the status of the smart home
    smart_home_print_status(smart_home);

    // Free the memory allocated for the smart home
    smart_home_free(smart_home);

    return 0;
}