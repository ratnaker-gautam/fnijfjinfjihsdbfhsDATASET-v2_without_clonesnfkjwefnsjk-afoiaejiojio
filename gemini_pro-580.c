//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the light states
#define LIGHT_OFF 0
#define LIGHT_ON  1

// Define the light commands
#define LIGHT_CMD_ON  "on"
#define LIGHT_CMD_OFF "off"

// Create a data structure to represent a light
typedef struct {
    int state;
} light;

// Create an array of lights
light lights[100];

// Initialize the lights
void light_init() {
    for (int i = 0; i < 100; i++) {
        lights[i].state = LIGHT_OFF;
    }
}

// Set the state of a light
void light_set_state(int light_num, int state) {
    if (light_num < 0 || light_num > 99) {
        printf("Invalid light number\n");
        return;
    }

    lights[light_num].state = state;
}

// Toggle the state of a light
void light_toggle(int light_num) {
    if (light_num < 0 || light_num > 99) {
        printf("Invalid light number\n");
        return;
    }

    lights[light_num].state = !lights[light_num].state;
}

// Print the state of a light
void light_print_state(int light_num) {
    if (light_num < 0 || light_num > 99) {
        printf("Invalid light number\n");
        return;
    }

    printf("Light %d is %s\n", light_num, lights[light_num].state ? "on" : "off");
}

// Process a light command
void light_process_command(int light_num, char *command) {
    if (light_num < 0 || light_num > 99) {
        printf("Invalid light number\n");
        return;
    }

    if (strcmp(command, LIGHT_CMD_ON) == 0) {
        light_set_state(light_num, LIGHT_ON);
    } else if (strcmp(command, LIGHT_CMD_OFF) == 0) {
        light_set_state(light_num, LIGHT_OFF);
    } else {
        printf("Invalid command\n");
    }
}

// Main function
int main() {
    // Initialize the lights
    light_init();

    // Process light commands
    char input[100];
    while (1) {
        printf("> ");
        scanf("%s", input);

        // Parse the input
        char *light_num_str = strtok(input, " ");
        char *command = strtok(NULL, " ");

        // Convert the light number to an integer
        int light_num = atoi(light_num_str);

        // Process the command
        light_process_command(light_num, command);
    }

    return 0;
}