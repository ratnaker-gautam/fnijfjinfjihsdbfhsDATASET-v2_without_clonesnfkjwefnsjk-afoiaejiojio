//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    char roomName[50];
    int lightStatus;
    int brightnessLevel;
    time_t lastUpdated;
} SmartLight;

void initializeLight(SmartLight *light, const char *room) {
    strncpy(light->roomName, room, sizeof(light->roomName));
    light->lightStatus = LIGHT_OFF;
    light->brightnessLevel = 0;
    light->lastUpdated = time(NULL);
}

void displayLightStatus(SmartLight *light) {
    char *status = light->lightStatus == LIGHT_ON ? "On" : "Off";
    printf("Room: %s | Status: %s | Brightness: %d | Last Updated: %s",
           light->roomName, status, light->brightnessLevel,
           ctime(&light->lastUpdated));
}

void turnOnLight(SmartLight *light, int brightness) {
    light->lightStatus = LIGHT_ON;
    light->brightnessLevel = brightness > 100 ? 100 : (brightness < 0 ? 0 : brightness);
    light->lastUpdated = time(NULL);
    printf("Turning on the light in %s at brightness %d%%.\n", light->roomName, light->brightnessLevel);
}

void turnOffLight(SmartLight *light) {
    light->lightStatus = LIGHT_OFF;
    light->brightnessLevel = 0;
    light->lastUpdated = time(NULL);
    printf("Turning off the light in %s.\n", light->roomName);
}

void adjustBrightness(SmartLight *light, int brightness) {
    if (light->lightStatus == LIGHT_ON) {
        light->brightnessLevel = brightness > 100 ? 100 : (brightness < 0 ? 0 : brightness);
        light->lastUpdated = time(NULL);
        printf("Adjusting brightness of %s to %d%%.\n", light->roomName, light->brightnessLevel);
    } else {
        printf("Cannot adjust brightness. The light in %s is currently off.\n", light->roomName);
    }
}

void simulateVoiceCommand(SmartLight *light, const char *command) {
    if (strcmp(command, "turn on") == 0) {
        turnOnLight(light, 75);
    } else if (strcmp(command, "turn off") == 0) {
        turnOffLight(light);
    } else if (strncmp(command, "set brightness", 15) == 0) {
        int newBrightness = atoi(command + 16);
        adjustBrightness(light, newBrightness);
    } else {
        printf("Unrecognized command: %s\n", command);
    }
}

void controlLightingSystem() {
    SmartLight livingRoom;
    initializeLight(&livingRoom, "Living Room");

    printf("Welcome to your Smart Home Lighting Control System!\n");

    char command[100];
    
    while (1) {
        displayLightStatus(&livingRoom);

        printf("Enter a command (turn on, turn off, set brightness <1-100>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Lighting Control System. Goodbye!\n");
            break;
        } else {
            simulateVoiceCommand(&livingRoom, command);
        }

        // Simulating periodic updates
        sleep(2);
    }
}

int main() {
    controlLightingSystem();
    return 0;
}