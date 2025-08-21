//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LENGTH 20

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[MAX_NAME_LENGTH];
    State state;
} SmartLight;

void initializeLights(SmartLight lights[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(lights[i].name, MAX_NAME_LENGTH, "Light %d", i + 1);
        lights[i].state = OFF;
    }
}

void printLightStatus(SmartLight lights[], int count) {
    printf("Smart Home Light Status:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
    }
    printf("\n");
}

void toggleLight(SmartLight *light) {
    light->state = (light->state == ON) ? OFF : ON;
}

void switchLight(SmartLight *light, State newState) {
    light->state = newState;
}

void turnOnAllLights(SmartLight lights[], int count) {
    for (int i = 0; i < count; i++) {
        switchLight(&lights[i], ON);
    }
}

void turnOffAllLights(SmartLight lights[], int count) {
    for (int i = 0; i < count; i++) {
        switchLight(&lights[i], OFF);
    }
}

int findLightByName(SmartLight lights[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // not found
}

void controlLight(SmartLight lights[], int count) {
    char command[50];
    while (1) {
        printf("Enter command (type 'help' for options): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "help") == 0) {
            printf("Available commands:\n");
            printf("  toggle <light_name> - Toggle the state of the light\n");
            printf("  on <light_name> - Turn on a specific light\n");
            printf("  off <light_name> - Turn off a specific light\n");
            printf("  status - Show the status of all lights\n");
            printf("  turn on all - Turn on all lights\n");
            printf("  turn off all - Turn off all lights\n");
            printf("  exit - Exit the program\n\n");
        } else if (strstr(command, "toggle ") == command) {
            char *lightName = command + 7;
            int index = findLightByName(lights, count, lightName);
            if (index != -1) {
                toggleLight(&lights[index]);
                printf("Toggled %s\n", lightName);
            } else {
                printf("Light %s not found\n", lightName);
            }
        } else if (strstr(command, "on ") == command) {
            char *lightName = command + 3;
            int index = findLightByName(lights, count, lightName);
            if (index != -1) {
                switchLight(&lights[index], ON);
                printf("Turned on %s\n", lightName);
            } else {
                printf("Light %s not found\n", lightName);
            }
        } else if (strstr(command, "off ") == command) {
            char *lightName = command + 4;
            int index = findLightByName(lights, count, lightName);
            if (index != -1) {
                switchLight(&lights[index], OFF);
                printf("Turned off %s\n", lightName);
            } else {
                printf("Light %s not found\n", lightName);
            }
        } else if (strcmp(command, "status") == 0) {
            printLightStatus(lights, count);
        } else if (strcmp(command, "turn on all") == 0) {
            turnOnAllLights(lights, count);
            printf("All lights turned on\n");
        } else if (strcmp(command, "turn off all") == 0) {
            turnOffAllLights(lights, count);
            printf("All lights turned off\n");
        } else {
            printf("Unknown command\n");
        }
    }
}

int main() {
    SmartLight lights[MAX_LIGHTS];
    initializeLights(lights, MAX_LIGHTS);
    controlLight(lights, MAX_LIGHTS);
    return 0;
}