//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the light structure
typedef struct {
    char name[50];
    bool on;
} light_t;

// Initialize the lights
light_t lights[MAX_LIGHTS] = {
    {"Living room", false},
    {"Kitchen", false},
    {"Bedroom", false},
    {"Bathroom", false},
    {"Hallway", false},
    {"Dining room", false},
    {"Office", false},
    {"Guest room", false},
    {"Laundry room", false},
    {"Garage", false}
};

// Set the on/off state of a light
void set_light(int index, bool on) {
    lights[index].on = on;
}

// Print the current status of all lights
void print_lights() {
    printf("\nCurrent light status:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].on) {
            printf("%s: On\n", lights[i].name);
        } else {
            printf("%s: Off\n", lights[i].name);
        }
    }
}

// Parse a command and execute the appropriate action
void parse_command(char *command) {
    char *light_name = strtok(command, " ");
    if (light_name == NULL) {
        printf("Invalid command.\n");
        return;
    }

    int light_index = -1;
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, light_name) == 0) {
            light_index = i;
            break;
        }
    }

    if (light_index == -1) {
        printf("Light not found.\n");
        return;
    }

    char *action = strtok(NULL, " ");
    if (action == NULL) {
        printf("Invalid command.\n");
        return;
    }

    if (strcmp(action, "on") == 0) {
        set_light(light_index, true);
        printf("%s turned on.\n", lights[light_index].name);
    } else if (strcmp(action, "off") == 0) {
        set_light(light_index, false);
        printf("%s turned off.\n", lights[light_index].name);
    } else {
        printf("Invalid action.\n");
    }
}

int main() {
    printf("Smart Home Light Control\n");
    printf("------------------------\n");
    print_lights();

    char command[100];
    while (true) {
        printf("\nEnter a command (e.g. \"Living room on\"): ");
        scanf("%s", command);
        parse_command(command);
    }

    return 0;
}