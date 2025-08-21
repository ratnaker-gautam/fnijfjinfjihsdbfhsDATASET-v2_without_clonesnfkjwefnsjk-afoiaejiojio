//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: Linus Torvalds
// Linus Torvalds-approved C Smart Home Light Control Example

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of lights in the house
#define MAX_LIGHTS 100

// Define the light states
typedef enum {
    OFF,
    ON,
    DIMMED
} light_state_t;

// Define the light structure
typedef struct {
    char *name;
    light_state_t state;
} light_t;

// Create an array of lights
light_t lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].name = NULL;
        lights[i].state = OFF;
    }
}

// Add a light to the array
int add_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name == NULL) {
            lights[i].name = strdup(name);
            return i;
        }
    }

    return -1;
}

// Turn on a light
void turn_on(int light_id) {
    if (light_id >= 0 && light_id < MAX_LIGHTS) {
        lights[light_id].state = ON;
    }
}

// Turn off a light
void turn_off(int light_id) {
    if (light_id >= 0 && light_id < MAX_LIGHTS) {
        lights[light_id].state = OFF;
    }
}

// Dim a light
void dim(int light_id) {
    if (light_id >= 0 && light_id < MAX_LIGHTS) {
        lights[light_id].state = DIMMED;
    }
}

// Get the state of a light
light_state_t get_state(int light_id) {
    if (light_id >= 0 && light_id < MAX_LIGHTS) {
        return lights[light_id].state;
    }

    return OFF;
}

// Print the status of all lights
void print_status() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s: ", lights[i].name);
        switch (lights[i].state) {
            case OFF:
                printf("OFF\n");
                break;
            case ON:
                printf("ON\n");
                break;
            case DIMMED:
                printf("DIMMED\n");
                break;
        }
    }
}

// Control the lights interactively
void interactive_control() {
    char input[100];

    while (true) {
        printf("> ");
        fgets(input, 100, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        int light_id = atoi(strtok(NULL, " "));

        if (strcmp(command, "on") == 0) {
            turn_on(light_id);
        } else if (strcmp(command, "off") == 0) {
            turn_off(light_id);
        } else if (strcmp(command, "dim") == 0) {
            dim(light_id);
        } else if (strcmp(command, "status") == 0) {
            print_status();
        } else if (strcmp(command, "quit") == 0) {
            break;
        }
    }
}

int main() {
    // Initialize the lights
    init_lights();

    // Add some lights to the array
    int light1_id = add_light("Bedroom");
    int light2_id = add_light("Kitchen");
    int light3_id = add_light("Living Room");

    // Control the lights interactively
    interactive_control();

    return 0;
}