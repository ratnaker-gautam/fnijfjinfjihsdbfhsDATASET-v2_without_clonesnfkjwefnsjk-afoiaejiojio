//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int is_on;
    int brightness; // 0 to 100 representing percentage
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

// Function declarations
void add_light(const char *name);
void turn_on_light(int index);
void turn_off_light(int index);
void set_brightness(int index, int brightness);
void display_lights();
void get_command();

int main() {
    printf("Welcome to the Smart Home Light Control System!\n");
    char command[100];

    // Load some initial lights
    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");

    while (1) {
        get_command();
    }

    return 0;
}

void add_light(const char *name) {
    if (light_count < MAX_LIGHTS) {
        strcpy(lights[light_count].name, name);
        lights[light_count].is_on = 0; // Start with light off
        lights[light_count].brightness = 0; // Start with brightness at 0
        light_count++;
        printf("Added light: %s\n", name);
    } else {
        printf("Cannot add more lights. Maximum limit reached!\n");
    }
}

void turn_on_light(int index) {
    if (index >= 0 && index < light_count) {
        lights[index].is_on = 1;
        lights[index].brightness = 100; // Default to full brightness
        printf("%s is now ON at 100%% brightness!\n", lights[index].name);
    }
}

void turn_off_light(int index) {
    if (index >= 0 && index < light_count) {
        lights[index].is_on = 0;
        lights[index].brightness = 0; // Reset brightness
        printf("%s is now OFF!\n", lights[index].name);
    }
}

void set_brightness(int index, int brightness) {
    if (index >= 0 && index < light_count) {
        if (brightness >= 0 && brightness <= 100) {
            lights[index].brightness = brightness;
            printf("%s brightness is set to %d%%!\n", lights[index].name, brightness);
        } else {
            printf("Brightness must be between 0 and 100!\n");
        }
    }
}

void display_lights() {
    printf("\nCurrent Light Settings:\n");
    for (int i = 0; i < light_count; i++) {
        printf("%d. %s - %s [Brightness: %d%%]\n", 
            i + 1, 
            lights[i].name,
            lights[i].is_on ? "ON" : "OFF",
            lights[i].brightness);
    }
    printf("\n");
}

void get_command() {
    char command[100];
    char name[NAME_LENGTH];
    int index, brightness;

    printf("Enter command (ADD, ON, OFF, BRIGHTNESS, SHOW, EXIT): ");
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = '\0'; // Remove trailing newline

    if (strcmp(command, "SHOW") == 0) {
        display_lights();
    } else if (strcmp(command, "EXIT") == 0) {
        printf("Exiting the Smart Home Light Control System. Goodbye!\n");
        exit(0);
    } else if (sscanf(command, "ADD %s", name) == 1) {
        add_light(name);
    } else if (sscanf(command, "ON %d", &index) == 1) {
        turn_on_light(index - 1);
    } else if (sscanf(command, "OFF %d", &index) == 1) {
        turn_off_light(index - 1);
    } else if (sscanf(command, "BRIGHTNESS %d %d", &index, &brightness) == 2) {
        set_brightness(index - 1, brightness);
    } else {
        printf("Invalid command! Please try again.\n");
    }
}