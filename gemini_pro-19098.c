//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the light
#define LIGHT_OFF 0
#define LIGHT_ON  1
#define LIGHT_DIM 2

// Define the commands that can be sent to the light
#define COMMAND_ON   1
#define COMMAND_OFF  2
#define COMMAND_DIM  3

// Define the maximum brightness of the light
#define MAX_BRIGHTNESS 100

// Create a structure to represent the light
typedef struct {
    int state;
    int brightness;
} light;

// Create a function to initialize the light
void light_init(light *l) {
    l->state = LIGHT_OFF;
    l->brightness = 0;
}

// Create a function to turn the light on
void light_on(light *l) {
    l->state = LIGHT_ON;
    l->brightness = MAX_BRIGHTNESS;
}

// Create a function to turn the light off
void light_off(light *l) {
    l->state = LIGHT_OFF;
    l->brightness = 0;
}

// Create a function to dim the light
void light_dim(light *l, int brightness) {
    l->state = LIGHT_DIM;
    l->brightness = brightness;
}

// Create a function to print the state of the light
void light_print(light *l) {
    switch (l->state) {
        case LIGHT_OFF:
            printf("The light is off.\n");
            break;
        case LIGHT_ON:
            printf("The light is on.\n");
            break;
        case LIGHT_DIM:
            printf("The light is dimmed to %d%%.\n", l->brightness);
            break;
    }
}

// Create a function to handle commands sent to the light
void light_handle_command(light *l, int command) {
    switch (command) {
        case COMMAND_ON:
            light_on(l);
            break;
        case COMMAND_OFF:
            light_off(l);
            break;
        case COMMAND_DIM:
            int brightness;
            printf("Enter the desired brightness (0-100): ");
            scanf("%d", &brightness);
            light_dim(l, brightness);
            break;
    }
}

// Create a main function to test the light
int main() {
    // Create a light
    light l;

    // Initialize the light
    light_init(&l);

    // Print the initial state of the light
    light_print(&l);

    // Handle commands until the user quits
    while (1) {
        int command;
        printf("Enter a command (1: on, 2: off, 3: dim, 4: quit): ");
        scanf("%d", &command);

        if (command == 4) {
            break;
        }

        light_handle_command(&l, command);

        // Print the new state of the light
        light_print(&l);
    }

    return 0;
}