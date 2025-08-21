//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 100
#define MAX_NAME_LENGTH 30
#define CHECK_INTERVAL 5 // in seconds

typedef struct {
    char name[MAX_NAME_LENGTH];
    int state; // 0 for OFF, 1 for ON
    int isMalfunctioning; // 0 if not, 1 if yes
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

// Function prototypes
void addDevice(const char *name);
void toggleDeviceState(int index);
void checkForMalfunctions();
void displayDeviceStates();
void paranoidAlert(const char *name);

int main() {
    printf("Welcome to the Paranoid Smart Home Automation System!\n");

    // Adding devices (in a real-world scenario, one might be added dynamically)
    addDevice("Living Room Light");
    addDevice("Bathroom Light");
    addDevice("Security Camera");
    addDevice("Thermostat");
    
    while (1) {
        displayDeviceStates();
        checkForMalfunctions();
        
        sleep(CHECK_INTERVAL); // Check every defined interval
    }

    return 0;
}

void addDevice(const char *name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, MAX_NAME_LENGTH);
        devices[deviceCount].state = 0; // Start with OFF state
        devices[deviceCount].isMalfunctioning = 0; // Assume it's working fine
        deviceCount++;
        printf("Device added: %s\n", name);
    } else {
        printf("Device limit reached! Can't add more devices.\n");
    }
}

void toggleDeviceState(int index) {
    if (index >= 0 && index < deviceCount) {
        devices[index].state = !devices[index].state; // Toggle the state
        printf("%s is now %s.\n", devices[index].name, devices[index].state ? "ON" : "OFF");
    } else {
        printf("Invalid device index!\n");
    }
}

void checkForMalfunctions() {
    for (int i = 0; i < deviceCount; i++) {
        // Introduce random malfunctioning scenario
        if (rand() % 15 == 0) { // Roughly a 6.67% chance
            devices[i].isMalfunctioning = 1;
            paranoidAlert(devices[i].name);
        }
    }
}

void displayDeviceStates() {
    printf("\nCurrent Device States:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("Device: %s, State: %s, Malfunctioning: %s\n", 
            devices[i].name, 
            devices[i].state ? "ON" : "OFF", 
            devices[i].isMalfunctioning ? "YES" : "NO");
    }
}

void paranoidAlert(const char *name) {
    printf("ALERT: Paranoid! Suspected MALFUNCTION detected in %s. Take immediate action!\n", name);
    // Here we might implement more paranoid logic such as shutting down other devices,
    // notifying authorities, etc.
    // For now, we're just simulating a state reset:
    printf("Initiating reset sequence for %s...\n", name);
    sleep(1); // Simulate reset time
    printf("Device %s has been reset. All systems are now potentially secure... for now.\n", name);
    // Reset the malfunction status
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].isMalfunctioning = 0;
        }
    }
}