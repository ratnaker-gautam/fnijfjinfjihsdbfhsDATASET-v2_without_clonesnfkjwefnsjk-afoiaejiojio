//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 30

typedef enum {
    OFF,
    ON,
    DIMMED
} LightState;

typedef struct {
    char name[NAME_LENGTH];
    LightState state;
    int brightness; // Scale from 0 to 100
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int total_lights = 0;

// Function to add a new light
void add_light(const char *name) {
    if (total_lights < MAX_LIGHTS) {
        strncpy(lights[total_lights].name, name, NAME_LENGTH);
        lights[total_lights].state = OFF;
        lights[total_lights].brightness = 0;
        total_lights++;
        printf("Added light: %s\n", name);
    } else {
        printf("Light limit reached. Cannot add more lights.\n");
    }
}

// Function to turn on a light
void turn_on_light(const char *name) {
    for (int i = 0; i < total_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = ON;
            lights[i].brightness = 100;
            printf("Turned on light: %s\n", name);
            return;
        }
    }
    printf("Light not found: %s\n", name);
}

// Function to turn off a light
void turn_off_light(const char *name) {
    for (int i = 0; i < total_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = OFF;
            lights[i].brightness = 0;
            printf("Turned off light: %s\n", name);
            return;
        }
    }
    printf("Light not found: %s\n", name);
}

// Function to dim a light
void dim_light(const char *name, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
        return;
    }

    for (int i = 0; i < total_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = DIMMED;
            lights[i].brightness = brightness;
            printf("Dimming light %s to %d%%\n", name, brightness);
            return;
        }
    }
    printf("Light not found: %s\n", name);
}

// Function to display all lights' states
void display_lights() {
    if (total_lights == 0) {
        printf("No lights available.\n");
        return;
    }
    
    printf("Current lights status:\n");
    for (int i = 0; i < total_lights; i++) {
        const char *stateStr;
        if (lights[i].state == OFF) {
            stateStr = "OFF";
        } else if (lights[i].state == ON) {
            stateStr = "ON";
        } else {
            stateStr = "DIMMED";
        }
        printf("Light: %s, State: %s, Brightness: %d%%\n", lights[i].name, stateStr, lights[i].brightness);
    }
}

// Main function to showcase light control menu
int main() {
    int choice, brightness;
    char name[NAME_LENGTH];

    printf("Welcome to the Smart Home Light Control System!\n");

    // Sample lights for demonstration
    add_light("Living Room");
    add_light("Bedroom");
    add_light("Kitchen");

    while (1) {
        printf("\nLight Control Menu:\n");
        printf("1. Turn On Light\n");
        printf("2. Turn Off Light\n");
        printf("3. Dim Light\n");
        printf("4. Display Lights\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter light name to turn on: ");
                scanf("%s", name);
                turn_on_light(name);
                break;
            case 2:
                printf("Enter light name to turn off: ");
                scanf("%s", name);
                turn_off_light(name);
                break;
            case 3:
                printf("Enter light name to dim: ");
                scanf("%s", name);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                dim_light(name, brightness);
                break;
            case 4:
                display_lights();
                break;
            case 5:
                printf("Exiting Smart Home Light Control System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}