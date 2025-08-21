//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of lights that can be controlled
#define MAX_LIGHTS 10

// Define the state of a light
typedef enum {
    LIGHT_OFF,
    LIGHT_ON
} light_state;

// Define the structure of a light
typedef struct {
    int id;
    char* name;
    light_state state;
} light;

// Initialize the lights
light lights[MAX_LIGHTS] = {
    {1, "Living Room Light", LIGHT_OFF},
    {2, "Kitchen Light", LIGHT_OFF},
    {3, "Bedroom Light", LIGHT_OFF},
    {4, "Bathroom Light", LIGHT_OFF},
    {5, "Office Light", LIGHT_OFF},
    {6, "Garage Light", LIGHT_OFF},
    {7, "Basement Light", LIGHT_OFF},
    {8, "Attic Light", LIGHT_OFF},
    {9, "Porch Light", LIGHT_OFF},
    {10, "Deck Light", LIGHT_OFF}
};

// Get the number of lights
int get_num_lights() {
    return sizeof(lights) / sizeof(light);
}

// Get the light by ID
light* get_light_by_id(int id) {
    for (int i = 0; i < get_num_lights(); i++) {
        if (lights[i].id == id) {
            return &lights[i];
        }
    }

    return NULL;
}

// Turn on a light
void turn_on_light(int id) {
    light* light = get_light_by_id(id);

    if (light != NULL) {
        light->state = LIGHT_ON;
    }
}

// Turn off a light
void turn_off_light(int id) {
    light* light = get_light_by_id(id);

    if (light != NULL) {
        light->state = LIGHT_OFF;
    }
}

// Print the status of all lights
void print_lights_status() {
    printf("ID\tName\t\tState\n");
    printf("---------------------------------------\n");

    for (int i = 0; i < get_num_lights(); i++) {
        printf("%d\t%-20s\t%s\n", lights[i].id, lights[i].name, lights[i].state == LIGHT_ON ? "ON" : "OFF");
    }
}

// Main function
int main() {
    // Get the user input
    int choice;

    do {
        printf("\nSmart Home Light Control\n");
        printf("-------------------------\n");
        printf("1. Turn on a light\n");
        printf("2. Turn off a light\n");
        printf("3. Print the status of all lights\n");
        printf("4. Quit\n");
        printf("> ");
        scanf("%d", &choice);

        // Handle the user's choice
        switch (choice) {
            case 1:
                // Get the light ID
                int id;

                printf("Enter the ID of the light you want to turn on: ");
                scanf("%d", &id);

                // Turn on the light
                turn_on_light(id);

                break;
            case 2:
                // Get the light ID
                id;

                printf("Enter the ID of the light you want to turn off: ");
                scanf("%d", &id);

                // Turn off the light
                turn_off_light(id);

                break;
            case 3:
                // Print the status of all lights
                print_lights_status();

                break;
            case 4:
                // Quit the program
                break;
            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    } while (choice != 4);

    return 0;
}