//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // For sleep function
#include <time.h>

#define MAX_LIGHTS 10
#define NAME_SIZE 30

typedef struct {
    char name[NAME_SIZE];
    int state; // 0 for OFF, 1 for ON
    int brightness; // 0 to 100
} Light;

void initializeLights(Light lights[], int count);
void printLights(Light lights[], int count);
void turnOnLight(Light* light);
void turnOffLight(Light* light);
void setBrightness(Light* light, int brightness);
void displayMenu();
void executeCommand(Light lights[], int count, const char* command);
int parseCommand(const char* command);

int main() {
    Light lights[MAX_LIGHTS];
    char command[256];

    initializeLights(lights, MAX_LIGHTS);
    printf("Welcome! The case of the missing light is on your hands.\n");

    while (1) {
        displayMenu();
        printf("Enter your command (or type 'exit' to quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            printf("Goodbye, dear detective!\n");
            break;
        }

        executeCommand(lights, MAX_LIGHTS, command);
    }

    return 0;
}

void initializeLights(Light lights[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(lights[i].name, NAME_SIZE, "Light %d", i + 1);
        lights[i].state = 0; // All lights start as OFF
        lights[i].brightness = 0; // Brightness starts at 0
    }
}

void printLights(Light lights[], int count) {
    printf("\nCurrent Light Status:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s, Brightness: %d%%\n", lights[i].name, 
            lights[i].state ? "ON" : "OFF", 
            lights[i].brightness);
    }
}

void turnOnLight(Light* light) {
    light->state = 1;
    light->brightness = 100; // Automatically set to full brightness
    printf("%s has been turned ON.\n", light->name);
}

void turnOffLight(Light* light) {
    light->state = 0;
    light->brightness = 0; // Reset brightness when turned off
    printf("%s has been turned OFF.\n", light->name);
}

void setBrightness(Light* light, int brightness) {
    if(brightness >= 0 && brightness <= 100) {
        light->brightness = brightness;
        printf("Brightness of %s set to %d%%.\n", light->name, brightness);
    } else {
        printf("Invalid brightness value. Please specify a value between 0 and 100.\n");
    }
}

void displayMenu() {
    printf("\nCommands available:\n");
    printf("1. status - Display the status of all lights.\n");
    printf("2. turn_on [1-10] - Turn on the specified light.\n");
    printf("3. turn_off [1-10] - Turn off the specified light.\n");
    printf("4. brightness [1-10] [0-100] - Set brightness for the specified light.\n");
}

void executeCommand(Light lights[], int count, const char* command) {
    char cmd[256];
    int lightNum, brightness;

    sscanf(command, "%s", cmd);

    if (strcmp(cmd, "status") == 0) {
        printLights(lights, count);
    } else if (sscanf(command, "turn_on %d", &lightNum) == 1 && lightNum >= 1 && lightNum <= count) {
        turnOnLight(&lights[lightNum - 1]);
    } else if (sscanf(command, "turn_off %d", &lightNum) == 1 && lightNum >= 1 && lightNum <= count) {
        turnOffLight(&lights[lightNum - 1]);
    } else if (sscanf(command, "brightness %d %d", &lightNum, &brightness) == 2 
            && lightNum >= 1 && lightNum <= count) {
        setBrightness(&lights[lightNum - 1], brightness);
    } else {
        printf("Invalid command, dear detective. Try again.\n");
    }
}