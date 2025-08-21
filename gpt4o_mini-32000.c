//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    int status; // 0 for off, 1 for on
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount >= MAX_DEVICES) {
        printf("Device capacity reached. Cannot add more devices.\n");
        return;
    }
    strcpy(devices[deviceCount].name, name);
    devices[deviceCount].status = 0; // Initialize device as off
    deviceCount++;
    printf("Device '%s' added successfully!\n", name);
}

void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status; // Toggle the status
            printf("Device '%s' is now %s.\n", name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void showDevices() {
    printf("Registered Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("- %s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
}

void controlClimate(int temperature) {
    printf("Setting the thermostat to %d degrees Celsius.\n", temperature);
}

void controlLighting(int intensity) {
    printf("Setting the lighting intensity to %d%%.\n", intensity);
}

void securityAlert() {
    printf("Security alert! Please check the system immediately.\n");
}

int main() {
    int choice;
    char name[50];
    
    // Sample devices
    addDevice("Living Room Light");
    addDevice("Bedroom Light");
    addDevice("Thermostat");
    addDevice("Security Camera");

    while (1) {
        printf("\nSmart Home Automation System\n");
        printf("1. Show devices\n");
        printf("2. Toggle device\n");
        printf("3. Control thermostat\n");
        printf("4. Control lighting\n");
        printf("5. Trigger security alert\n");
        printf("6. Exit\n");
        printf("Choose an option (1-6): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                showDevices();
                break;
            case 2:
                printf("Enter device name to toggle: ");
                scanf("%s", name);
                toggleDevice(name);
                break;
            case 3: {
                int temp;
                printf("Enter desired temperature: ");
                scanf("%d", &temp);
                controlClimate(temp);
                break;
            }
            case 4: {
                int intensity;
                printf("Enter lighting intensity (0-100): ");
                scanf("%d", &intensity);
                if (intensity < 0 || intensity > 100) {
                    printf("Invalid intensity value. Please enter a value between 0-100.\n");
                } else {
                    controlLighting(intensity);
                }
                break;
            }
            case 5:
                securityAlert();
                break;
            case 6:
                printf("Exiting the smart home system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}