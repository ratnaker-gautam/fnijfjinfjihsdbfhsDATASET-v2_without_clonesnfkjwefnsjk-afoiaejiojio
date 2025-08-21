//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_DEVICES 5
#define MAX_LENGTH 50

// Device structure
typedef struct {
    char name[MAX_LENGTH];
    int status; // 0 for off, 1 for on
} Device;

// Function prototypes
void initializeDevices(Device devices[]);
void displayDevices(Device devices[]);
void controlDevice(Device devices[], int deviceIndex, int command);
void displayMenu();

// Main function
int main() {
    Device devices[NUM_DEVICES];
    int command, deviceIndex;

    initializeDevices(devices);

    while (1) {
        displayDevices(devices);
        displayMenu();
        printf("Enter your command (1-5 for control, 0 to exit): ");
        scanf("%d", &command);

        if (command == 0) {
            printf("Farewell, noble lord, until we meet again!\n");
            break;
        } else if (command >= 1 && command <= NUM_DEVICES) {
            printf("Enter your command for %s (1 for on, 0 for off): ", devices[command - 1].name);
            scanf("%d", &deviceIndex);
            controlDevice(devices, command - 1, deviceIndex);
        } else {
            printf("Alas! That command is not recognized!\n");
        }

        printf("\n");
    }

    return 0;
}

// Initialize the devices
void initializeDevices(Device devices[]) {
    strncpy(devices[0].name, "Magic Lantern", MAX_LENGTH);
    devices[0].status = 0; // Off

    strncpy(devices[1].name, "Fireplace", MAX_LENGTH);
    devices[1].status = 0; // Off

    strncpy(devices[2].name, "Maid's Bell", MAX_LENGTH);
    devices[2].status = 0; // Off

    strncpy(devices[3].name, "Castle Gates", MAX_LENGTH);
    devices[3].status = 0; // Off

    strncpy(devices[4].name, "Fortune Telling Wheel", MAX_LENGTH);
    devices[4].status = 0; // Off
}

// Display the status of all devices
void displayDevices(Device devices[]) {
    printf("=== Status of Enchanted Devices ===\n");
    for (int i = 0; i < NUM_DEVICES; i++) {
        printf("%d. %s: %s\n", i + 1, devices[i].name, devices[i].status ? "Lit" : "Dimmed");
    }
}

// Control the devices (turn on/off)
void controlDevice(Device devices[], int deviceIndex, int command) {
    if (command == 1) {
        devices[deviceIndex].status = 1;
        printf("The %s is now lit! \n", devices[deviceIndex].name);
    } else if (command == 0) {
        devices[deviceIndex].status = 0;
        printf("The %s is now dimmed. \n", devices[deviceIndex].name);
    } else {
        printf("The command is not valid for the %s!\n", devices[deviceIndex].name);
    }
}

// Display the command menu
void displayMenu() {
    printf("=== Command Menu ===\n");
    printf("1. Control Magic Lantern\n");
    printf("2. Control Fireplace\n");
    printf("3. Control Maid's Bell\n");
    printf("4. Control Castle Gates\n");
    printf("5. Control Fortune Telling Wheel\n");
}