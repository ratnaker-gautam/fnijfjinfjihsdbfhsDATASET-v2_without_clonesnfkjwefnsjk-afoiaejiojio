//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int is_on;
    int brightness; // Range from 0 to 100
} Light;

Light lights[MAX_ROOMS];
int room_count = 0;

void initialize_lights() {
    room_count = 0;
}

void add_light(const char* name) {
    if (room_count < MAX_ROOMS) {
        strncpy(lights[room_count].name, name, MAX_NAME_LENGTH - 1);
        lights[room_count].name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null-termination
        lights[room_count].is_on = 0; // Light initially off
        lights[room_count].brightness = 0; // Default brightness
        room_count++;
        printf("Added light: %s\n", name);
    } else {
        printf("Cannot add more lights. Maximum capacity reached.\n");
    }
}

void toggle_light(const char* name) {
    for (int i = 0; i < room_count; i++) {
        if (strcasecmp(lights[i].name, name) == 0) {
            lights[i].is_on = !lights[i].is_on; // Toggle the light state
            printf("%s is now %s.\n", lights[i].name, lights[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Light %s not found.\n", name);
}

void set_brightness(const char* name, int brightness) {
    for (int i = 0; i < room_count; i++) {
        if (strcasecmp(lights[i].name, name) == 0) {
            if (brightness >= 0 && brightness <= 100) {
                lights[i].brightness = brightness;
                printf("Brightness of %s set to %d%%.\n", lights[i].name, brightness);
            } else {
                printf("Brightness value must be between 0 and 100.\n");
            }
            return;
        }
    }
    printf("Light %s not found.\n", name);
}

void list_lights() {
    printf("Current Lights Status:\n");
    for (int i = 0; i < room_count; i++) {
        printf("%s - %s, Brightness: %d%%\n", 
               lights[i].name, 
               lights[i].is_on ? "ON" : "OFF", 
               lights[i].brightness);
    }
}

void parse_command(char* command) {
    char action[20];
    char name[MAX_NAME_LENGTH];
    int brightness;

    // Scan the command to separate action, light name and brightness
    if (sscanf(command, "%s %s %d", action, name, &brightness) == 3) {
        if (strcasecmp(action, "set_brightness") == 0) {
            set_brightness(name, brightness);
        }
    } else if (sscanf(command, "%s %s", action, name) == 2) {
        if (strcasecmp(action, "toggle") == 0) {
            toggle_light(name);
        } else if (strcasecmp(action, "list") == 0) {
            list_lights();
        } else {
            printf("Unrecognized command: %s\n", command);
        }
    } else {
        printf("Invalid command format.\n");
    }
}

int main() {
    char command[100];

    initialize_lights();

    // Adding some default lights
    add_light("LivingRoom");
    add_light("Bedroom");
    add_light("Kitchen");

    printf("Welcome to the Smart Home Light Control System!\n");
    printf("Enter commands to control the lights. Type 'exit' to quit.\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);

        // Remove newline character from input
        command[strcspn(command, "\n")] = 0;

        // Exit condition
        if (strcasecmp(command, "exit") == 0) {
            printf("Exiting Smart Home Light Control System. Goodbye!\n");
            break;
        }

        parse_command(command);
    }

    return 0;
}