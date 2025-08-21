//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_AC_DEVICES 5
#define MAX_LIGHTS 10
#define MAX_DOORS 3

typedef enum { OFF, ON } DeviceState;

typedef struct {
    char name[20];
    DeviceState state;
} SmartDevice;

SmartDevice ac_units[MAX_AC_DEVICES];
SmartDevice lights[MAX_LIGHTS];
SmartDevice doors[MAX_DOORS];

void initializeDevices() {
    srand(time(NULL));

    for (int i = 0; i < MAX_AC_DEVICES; i++) {
        snprintf(ac_units[i].name, sizeof(ac_units[i].name), "AC #%d", i + 1);
        ac_units[i].state = (rand() % 2 == 0) ? OFF : ON;
    }

    for (int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Light #%d", i + 1);
        lights[i].state = (rand() % 2 == 0) ? OFF : ON;
    }

    for (int i = 0; i < MAX_DOORS; i++) {
        snprintf(doors[i].name, sizeof(doors[i].name), "Door #%d", i + 1);
        doors[i].state = (rand() % 2 == 0) ? OFF : ON;
    }
}

void toggleDevice(SmartDevice *device) {
    device->state = (device->state == OFF) ? ON : OFF;
    printf("%s is now %s\n", device->name, (device->state == ON) ? "ON" : "OFF");
}

void reportStatus() {
    printf("Current smart home status:\n");
    for (int i = 0; i < MAX_AC_DEVICES; i++) {
        printf("%s - %s\n", ac_units[i].name, (ac_units[i].state == ON) ? "ON" : "OFF");
    }
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s - %s\n", lights[i].name, (lights[i].state == ON) ? "ON" : "OFF");
    }
    for (int i = 0; i < MAX_DOORS; i++) {
        printf("%s - %s\n", doors[i].name, (doors[i].state == ON) ? "OPEN" : "CLOSED");
    }
}

void automateYourHome() {
    char command[50];
    printf("Welcome to the hysterically funny Smart Home Automation System!\n");
    printf("Type 'status' to see all devices, 'toggle [device]' to toggle one, or 'exit' to quit:\n");

    while (1) {
        printf("What is your command? ");
        scanf("%s", command);
        
        if (strcmp(command, "status") == 0) {
            reportStatus();
        } else if (strncmp(command, "toggle", 6) == 0) {
            char deviceName[20];
            sscanf(command + 7, "%s", deviceName);

            int found = 0;

            for (int i = 0; i < MAX_AC_DEVICES; i++) {
                if (strcmp(ac_units[i].name, deviceName) == 0) {
                    toggleDevice(&ac_units[i]);
                    found = 1;
                    break;
                }
            }

            for (int i = 0; i < MAX_LIGHTS; i++) {
                if (strcmp(lights[i].name, deviceName) == 0) {
                    toggleDevice(&lights[i]);
                    found = 1;
                    break;
                }
            }

            for (int i = 0; i < MAX_DOORS; i++) {
                if (strcmp(doors[i].name, deviceName) == 0) {
                    toggleDevice(&doors[i]);
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Oops! That device doesn't exist! Did it run away? 😂\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Alright! Don't let the door hit you on the way out!\n");
            break;
        } else {
            printf("I didn’t quite catch that. Please speak human! 🙊\n");
        }
    }
}

int main() {
    initializeDevices();
    automateYourHome();
    return 0;
}