//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define NAME_LEN 50

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[NAME_LEN];
    State state;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, NAME_LEN);
        devices[deviceCount].state = OFF;
        deviceCount++;
        printf("Ah, the device '%s' has been added to our list of contraptions.\n", name);
    } else {
        printf("Alas! We have reached the limits of our device collection.\n");
    }
}

void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            const char* stateStr = (devices[i].state == ON) ? "on" : "off";
            printf("The device '%s' has been turned %s, illuminating our abode!\n", name, stateStr);
            return;
        }
    }
    printf("The device '%s' remains a mystery to me.\n", name);
}

void statusReport() {
    printf("\n=== Current Device Status ===\n");
    for (int i = 0; i < deviceCount; i++) {
        const char* stateStr = (devices[i].state == ON) ? "on" : "off";
        printf("Device: %s is currently %s.\n", devices[i].name, stateStr);
    }
    printf("=============================\n");
}

void findDevice(const char* searchString) {
    printf("Let us embark on a search for devices containing: '%s'\n", searchString);
    int found = 0;
    for (int i = 0; i < deviceCount; i++) {
        if (strstr(devices[i].name, searchString) != NULL) {
            printf("Found: %s is currently %s.\n", devices[i].name, devices[i].state == ON ? "on" : "off");
            found++;
        }
    }
    if (found == 0) {
        printf("Alas! No device matches our search.\n");
    }
}

int main() {
    char command[100];
    char deviceName[NAME_LEN];
    printf("Welcome to our humble abode, where technology meets intuition. How may I assist you today?\n");

    while (1) {
        printf("Enter a command (add, toggle, report, find, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove trailing newline

        if (strcmp(command, "add") == 0) {
            printf("What device would you like to add? ");
            fgets(deviceName, sizeof(deviceName), stdin);
            deviceName[strcspn(deviceName, "\n")] = '\0'; // Remove trailing newline
            addDevice(deviceName);
        } else if (strcmp(command, "toggle") == 0) {
            printf("Which device shall I toggle? ");
            fgets(deviceName, sizeof(deviceName), stdin);
            deviceName[strcspn(deviceName, "\n")] = '\0'; // Remove trailing newline
            toggleDevice(deviceName);
        } else if (strcmp(command, "report") == 0) {
            statusReport();
        } else if (strcmp(command, "find") == 0) {
            printf("What search term should I use? ");
            fgets(deviceName, sizeof(deviceName), stdin);
            deviceName[strcspn(deviceName, "\n")] = '\0'; // Remove trailing newline
            findDevice(deviceName);
        } else if (strcmp(command, "exit") == 0) {
            printf("Very well! Until we meet again in this realm of intelligence.\n");
            break;
        } else {
            printf("My dear Watson, that command escapes me.\n");
        }
    }

    return 0;
}