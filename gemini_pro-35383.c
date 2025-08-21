//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of lights in the smart home.
#define MAX_LIGHTS 10

// Define the different states of a light.
typedef enum {
    LIGHT_OFF,
    LIGHT_ON,
    LIGHT_DIMMED
} light_state_t;

// Define the structure of a light.
typedef struct {
    char name[32];
    light_state_t state;
    int brightness;
} light_t;

// Define the structure of a smart home.
typedef struct {
    light_t lights[MAX_LIGHTS];
    int num_lights;
} smart_home_t;

// Create a new smart home.
smart_home_t* smart_home_create() {
    smart_home_t* smart_home = malloc(sizeof(smart_home_t));
    if (smart_home == NULL) {
        return NULL;
    }

    smart_home->num_lights = 0;

    return smart_home;
}

// Destroy a smart home.
void smart_home_destroy(smart_home_t* smart_home) {
    if (smart_home == NULL) {
        return;
    }

    free(smart_home);
}

// Add a light to a smart home.
bool smart_home_add_light(smart_home_t* smart_home, const char* name) {
    if (smart_home == NULL || name == NULL) {
        return false;
    }

    if (smart_home->num_lights >= MAX_LIGHTS) {
        return false;
    }

    strcpy(smart_home->lights[smart_home->num_lights].name, name);
    smart_home->lights[smart_home->num_lights].state = LIGHT_OFF;
    smart_home->lights[smart_home->num_lights].brightness = 0;

    smart_home->num_lights++;

    return true;
}

// Turn on a light in a smart home.
bool smart_home_turn_on_light(smart_home_t* smart_home, const char* name) {
    if (smart_home == NULL || name == NULL) {
        return false;
    }

    for (int i = 0; i < smart_home->num_lights; i++) {
        if (strcmp(smart_home->lights[i].name, name) == 0) {
            smart_home->lights[i].state = LIGHT_ON;
            return true;
        }
    }

    return false;
}

// Turn off a light in a smart home.
bool smart_home_turn_off_light(smart_home_t* smart_home, const char* name) {
    if (smart_home == NULL || name == NULL) {
        return false;
    }

    for (int i = 0; i < smart_home->num_lights; i++) {
        if (strcmp(smart_home->lights[i].name, name) == 0) {
            smart_home->lights[i].state = LIGHT_OFF;
            return true;
        }
    }

    return false;
}

// Dim a light in a smart home.
bool smart_home_dim_light(smart_home_t* smart_home, const char* name, int brightness) {
    if (smart_home == NULL || name == NULL) {
        return false;
    }

    for (int i = 0; i < smart_home->num_lights; i++) {
        if (strcmp(smart_home->lights[i].name, name) == 0) {
            smart_home->lights[i].state = LIGHT_DIMMED;
            smart_home->lights[i].brightness = brightness;
            return true;
        }
    }

    return false;
}

// Print the status of all the lights in a smart home.
void smart_home_print_status(smart_home_t* smart_home) {
    if (smart_home == NULL) {
        return;
    }

    for (int i = 0; i < smart_home->num_lights; i++) {
        printf("%s: ", smart_home->lights[i].name);

        switch (smart_home->lights[i].state) {
            case LIGHT_OFF:
                printf("off\n");
                break;
            case LIGHT_ON:
                printf("on\n");
                break;
            case LIGHT_DIMMED:
                printf("dimmed to %d%%\n", smart_home->lights[i].brightness);
                break;
        }
    }
}

int main() {
    // Create a new smart home.
    smart_home_t* smart_home = smart_home_create();

    // Add some lights to the smart home.
    smart_home_add_light(smart_home, "Kitchen");
    smart_home_add_light(smart_home, "Living Room");
    smart_home_add_light(smart_home, "Bedroom");

    // Turn on the kitchen light.
    smart_home_turn_on_light(smart_home, "Kitchen");

    // Dim the living room light to 50%.
    smart_home_dim_light(smart_home, "Living Room", 50);

    // Turn off the bedroom light.
    smart_home_turn_off_light(smart_home, "Bedroom");

    // Print the status of all the lights in the smart home.
    smart_home_print_status(smart_home);

    // Destroy the smart home.
    smart_home_destroy(smart_home);

    return 0;
}