//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 5

typedef struct {
    char name[20];
    int status; // 1 for ON, 0 for OFF
} Device;

Device lights[MAX_DEVICES];
Device thermostat;
Device securityCamera;

void initializeDevices() {
    // Initialize lights
    for (int i = 0; i < MAX_DEVICES; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Living Room Light %d", i + 1);
        lights[i].status = 0; // All lights are OFF initially
    }
    
    // Initialize thermostat
    strcpy(thermostat.name, "Thermostat");
    thermostat.status = 20; // Set to a default temperature of 20 degrees Celsius

    // Initialize Security Camera
    strcpy(securityCamera.name, "Security Camera");
    securityCamera.status = 0; // Security camera is OFF initially
}

void toggleDevice(Device* device) {
    if (strcmp(device->name, "Thermostat") == 0) {
        printf("%s set to %d degrees.\n", device->name, device->status);
        return;
    }
    device->status = !device->status;
    printf("%s is now %s.\n", device->name, device->status ? "ON" : "OFF");
}

void controlThermostat() {
    int temperature;
    printf("Enter the desired temperature (current: %d degrees): ", thermostat.status);
    scanf("%d", &temperature);
    thermostat.status = temperature;
    printf("Thermostat set to %d degrees.\n", thermostat.status);
}

void activateSecurityCamera() {
    securityCamera.status = 1; // activate
    printf("%s is now ON.\n", securityCamera.name);
}

void deactivateSecurityCamera() {
    securityCamera.status = 0; // deactivate
    printf("%s is now OFF.\n", securityCamera.name);
}

void displayStatus() {
    printf("\n--- Smart Home Status ---\n");
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].status ? "ON" : "OFF");
    }
    printf("%s: %d degrees\n", thermostat.name, thermostat.status);
    printf("%s: %s\n\n", securityCamera.name, securityCamera.status ? "ON" : "OFF");
}

int main() {
    int choice;
    initializeDevices();

    while (1) {
        printf("Welcome to your Smart Home Control!\n");
        printf("1. Toggle Living Room Light\n");
        printf("2. Control Thermostat\n");
        printf("3. Activate Security Camera\n");
        printf("4. Deactivate Security Camera\n");
        printf("5. View Status of all Devices\n");
        printf("6. Exit\n");
        printf("Please enter your choice: ");
        
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                for (int i = 0; i < MAX_DEVICES; i++) {
                    toggleDevice(&lights[i]);
                }
                break;
            case 2:
                controlThermostat();
                break;
            case 3:
                activateSecurityCamera();
                break;
            case 4:
                deactivateSecurityCamera();
                break;
            case 5:
                displayStatus();
                break;
            case 6:
                printf("Exiting Smart Home Control. Have a great day!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    return 0;
}