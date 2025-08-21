//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define MAX_DEVICES 10
#define NAME_SIZE 30

// Device structure
typedef struct {
    char name[NAME_SIZE];
    int status; // 1 for ON, 0 for OFF
    int id;
} Device;

// Global variables
Device devices[MAX_DEVICES];
int device_count = 0;

// Function prototypes
void* device_status_monitor(void* arg);
void add_device(char* name);
void toggle_device(int id);
void print_devices();
int get_device_by_name(char* name);

// Main function
int main() {
    pthread_t monitor_thread;
    char command[100];

    // Initial devices
    add_device("Living Room Light");
    add_device("Kitchen Light");
    add_device("Heating System");
    
    // Start the status monitor thread
    pthread_create(&monitor_thread, NULL, device_status_monitor, NULL);

    printf("Welcome to the Smart Home Automation System!\n");
    printf("Available commands: ADD, TOGGLE, STATUS, EXIT\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        strtok(command, "\n"); // Remove trailing newline

        if (strncmp(command, "ADD", 3) == 0) {
            char name[NAME_SIZE];
            sscanf(command + 4, "%[^\n]", name);
            add_device(name);
            printf("Device '%s' added.\n", name);
        } else if (strncmp(command, "TOGGLE", 6) == 0) {
            char name[NAME_SIZE];
            sscanf(command + 7, "%[^\n]", name);
            int id = get_device_by_name(name);
            if (id != -1) {
                toggle_device(id);
                printf("Device '%s' toggled. Current status: %s\n", name, devices[id].status ? "ON" : "OFF");
            } else {
                printf("Device '%s' not found.\n", name);
            }
        } else if (strncmp(command, "STATUS", 6) == 0) {
            print_devices();
        } else if (strncmp(command, "EXIT", 4) == 0) {
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    // Cleanup
    pthread_cancel(monitor_thread);
    pthread_join(monitor_thread, NULL);
    printf("Exiting Smart Home Automation System. Goodbye!\n");

    return 0;
}

// Add device to the system
void add_device(char* name) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].status = 0; // Set as OFF initially
        devices[device_count].id = device_count;
        device_count++;
    } else {
        printf("Device limit reached! Can't add more devices.\n");
    }
}

// Toggle device status
void toggle_device(int id) {
    devices[id].status = !devices[id].status; // Toggle status
}

// Print current status of all devices
void print_devices() {
    printf("\nCurrent Device Status:\n");
    for (int i = 0; i < device_count; i++) {
        printf("- %s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
}

// Monitor the status of devices and print periodic updates
void* device_status_monitor(void* arg) {
    while (1) {
        sleep(10); // Check every 10 seconds
        printf("\n[Monitor] Checking device statuses...\n");
        for (int i = 0; i < device_count; i++) {
            printf("Device '%s' is currently %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
        }
    }
}

// Get device ID by name
int get_device_by_name(char* name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            return devices[i].id;
        }
    }
    return -1; // Device not found
}