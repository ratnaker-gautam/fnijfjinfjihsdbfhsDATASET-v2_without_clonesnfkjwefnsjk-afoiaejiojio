//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 100
#define LIGHT_NAME_LENGTH 50

typedef struct {
    char name[LIGHT_NAME_LENGTH];
    int is_on;
    int brightness; // a value from 0 to 100
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char* name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, LIGHT_NAME_LENGTH);
        lights[light_count].is_on = 0; // Initially off
        lights[light_count].brightness = 0; // Initially off
        light_count++;
        printf("Added light: %s\n", name);
    } else {
        printf("Cannot add more lights - limit reached!\n");
    }
}

void toggle_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on = !lights[i].is_on;
            printf("Toggled light: %s. Is now %s.\n", name, lights[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Light with name %s not found.\n", name);
}

void set_brightness(const char* name, int brightness) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            if (brightness < 0 || brightness > 100) {
                printf("Brightness must be between 0 and 100.\n");
            } else {
                lights[i].brightness = brightness;
                printf("Set brightness of %s to %d%%.\n", name, brightness);
            }
            return;
        }
    }
    printf("Light with name %s not found.\n", name);
}

void list_lights() {
    if (light_count == 0) {
        printf("No lights found.\n");
        return;
    }
    
    printf("Current lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf("- %s: %s, Brightness: %d%%\n", 
                lights[i].name,
                lights[i].is_on ? "ON" : "OFF",
                lights[i].brightness);
    }
}

void turn_on_all() {
    for (int i = 0; i < light_count; i++) {
        lights[i].is_on = 1;
        lights[i].brightness = 100; // Max brightness
        printf("Turned on all lights: %s is ON at 100%% brightness.\n", lights[i].name);
    }
}

void turn_off_all() {
    for (int i = 0; i < light_count; i++) {
        lights[i].is_on = 0;
        lights[i].brightness = 0; // Turned off
        printf("Turned off all lights: %s is OFF.\n", lights[i].name);
    }
}

int main() {
    int choice;
    char light_name[LIGHT_NAME_LENGTH];
    int brightness;

    // Adding some lights initially
    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");
    add_light("Bathroom");

    while (1) {
        printf("\nSmart Home Light Control\n");
        printf("1. List Lights\n");
        printf("2. Toggle Light\n");
        printf("3. Set Brightness\n");
        printf("4. Turn On All Lights\n");
        printf("5. Turn Off All Lights\n");
        printf("6. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                list_lights();
                break;
            case 2:
                printf("Enter light name to toggle: ");
                scanf("%s", light_name);
                toggle_light(light_name);
                break;
            case 3:
                printf("Enter light name to set brightness: ");
                scanf("%s", light_name);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                set_brightness(light_name, brightness);
                break;
            case 4:
                turn_on_all();
                break;
            case 5:
                turn_off_all();
                break;
            case 6:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
        sleep(1); // Short pause before next input
    }

    return 0;
}