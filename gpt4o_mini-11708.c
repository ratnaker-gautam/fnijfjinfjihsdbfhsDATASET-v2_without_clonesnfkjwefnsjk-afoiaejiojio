//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 100
#define NAME_LEN 30

// Structure to store device information
typedef struct {
    char name[NAME_LEN];
    char type[NAME_LEN];
    int status; // 0 = OFF, 1 = ON
} Device;

// Array of devices
Device devices[MAX_DEVICES];
int deviceCount = 0;

// Function to add a device to the system
void addDevice(const char* name, const char* type) {
    if (deviceCount < MAX_DEVICES) {
        strcpy(devices[deviceCount].name, name);
        strcpy(devices[deviceCount].type, type);
        devices[deviceCount].status = 0; // Initially OFF
        deviceCount++;
        printf("Device %s (%s) added successfully.\n", name, type);
    } else {
        printf("Device limit reached, cannot add more devices.\n");
    }
}

// Function to toggle the status of a device
void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status;
            printf("Device %s is now %s.\n", name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

// Function to display the status of all devices
void displayDevices() {
    printf("\n=== Smart Home Status ===\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("Device: %s (%s) - Status: %s\n", 
            devices[i].name, 
            devices[i].type, 
            devices[i].status ? "ON" : "OFF");
    }
    printf("=========================\n");
}

// Function to simulate an automated daily routine
void dailyRoutine() {
    printf("Starting daily routine...\n");

    // Simulate the house settings for the day
    toggleDevice("Living Room Lights");
    toggleDevice("Coffee Maker");
    sleep(2);
    
    toggleDevice("Living Room Lights");
    toggleDevice("Outdoor Lighting");
    sleep(2);
    
    toggleDevice("Air Conditioner");
    sleep(2);

    printf("Daily routine completed.\n");
}

int main() {
    // Adding devices
    addDevice("Living Room Lights", "Lighting");
    addDevice("Kitchen Lights", "Lighting");
    addDevice("Coffee Maker", "Appliance");
    addDevice("Air Conditioner", "Climate Control");
    addDevice("Outdoor Lighting", "Lighting");

    // Display initial status
    displayDevices();
    
    // Manual Device Control
    char command[NAME_LEN];
    while(1) {
        printf("\nEnter a command (toggle [device], status, routine, exit): ");
        fgets(command, NAME_LEN, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        } 
        else if (strcmp(command, "status") == 0) {
            displayDevices();
        } 
        else if (strncmp(command, "toggle ", 7) == 0) {
            char deviceName[NAME_LEN];
            sscanf(command + 7, "%s", deviceName);
            toggleDevice(deviceName);
        } 
        else if (strcmp(command, "routine") == 0) {
            dailyRoutine();
        } 
        else {
            printf("Unknown command: %s\n", command);
        }
    }

    printf("Shutting down the Smart Home system.\n");
    return 0;
}