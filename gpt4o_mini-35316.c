//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    char name[30];
    int brightness; // 0 to 100
} Light;

void initializeLight(Light *light, const char *name) {
    strcpy(light->name, name);
    light->brightness = 0; // off
}

void turnOnLight(Light *light) {
    light->brightness = 100;
    printf("%s is now ON at %d%% brightness!\n", light->name, light->brightness);
}

void turnOffLight(Light *light) {
    light->brightness = 0;
    printf("%s is now OFF!\n", light->name);
}

void setBrightness(Light *light, int level) {
    if (level < 0) 
        light->brightness = 0;
    else if (level > 100) 
        light->brightness = 100;
    else 
        light->brightness = level;

    printf("%s brightness set to %d%%!\n", light->name, light->brightness);
}

void displayStatus(Light *light) {
    printf("Status of %s: %s at %d%% brightness.\n",
           light->name,
           light->brightness > 0 ? "ON" : "OFF",
           light->brightness);
}

int main() {
    Light livingRoomLight;
    initializeLight(&livingRoomLight, "Living Room Light");

    char command[50];
    int brightnessLevel;

    printf("Welcome to your Smart Home Light Control System!\n");
    printf("You can control the '%s'. Type 'help' for a list of commands.\n", livingRoomLight.name);

    while (1) {
        printf("\nEnter a command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Strip newline character

        if (strcmp(command, "on") == 0) {
            turnOnLight(&livingRoomLight);
        } else if (strcmp(command, "off") == 0) {
            turnOffLight(&livingRoomLight);
        } else if (sscanf(command, "set %d", &brightnessLevel) == 1) {
            setBrightness(&livingRoomLight, brightnessLevel);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&livingRoomLight);
        } else if (strcmp(command, "help") == 0) {
            printf("Available commands:\n");
            printf("  on - Turn the light on.\n");
            printf("  off - Turn the light off.\n");
            printf("  set <level> - Set brightness level (0-100).\n");
            printf("  status - Display current light status.\n");
            printf("  help - Show this help message.\n");
            printf("  exit - Exit the program.\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Light Control System. Goodbye!\n");
            break;
        } else {
            printf("Invalid command! Type 'help' for assistance.\n");
        }

        sleep(1); // Adding a little delay for a smoother experience
    }

    return 0;
}