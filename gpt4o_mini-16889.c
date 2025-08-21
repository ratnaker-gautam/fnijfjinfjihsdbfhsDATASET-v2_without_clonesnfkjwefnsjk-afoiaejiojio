//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef enum {
    LIGHT,
    THERMOSTAT,
    DOOR_LOCK,
    UNKNOWN
} DeviceType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    DeviceType type;
    int status; // 0 = OFF, 1 = ON
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

// Function declarations
void initialize_devices();
void list_devices();
void toggle_device(const char *name);
void control_device(const char *name, int command);
void signal_handler(int signal);

int main() {
    signal(SIGINT, signal_handler);
    initialize_devices();
    
    char command[256];
    while (1) {
        printf("\nSmart Home Automation System\n");
        printf("1. List Devices\n");
        printf("2. Toggle Device\n");
        printf("3. Control Device\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        fgets(command, sizeof(command), stdin);
        int choice = atoi(command);
        
        switch (choice) {
            case 1:
                list_devices();
                break;
            case 2:
                printf("Enter device name to toggle: ");
                fgets(command, sizeof(command), stdin);
                command[strcspn(command, "\n")] = 0; // Remove newline
                toggle_device(command);
                break;
            case 3:
                printf("Enter device name: ");
                fgets(command, sizeof(command), stdin);
                command[strcspn(command, "\n")] = 0; // Remove newline
                printf("Enter command (0=OFF, 1=ON): ");
                fgets(command + strlen(command), sizeof(command) - strlen(command), stdin);
                int cmd = atoi(command + strlen(command) - 2); // Read last input
                control_device(command, cmd);
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}

void initialize_devices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].type = LIGHT;
    devices[0].status = 0; // OFF

    strcpy(devices[1].name, "Bedroom Thermostat");
    devices[1].type = THERMOSTAT;
    devices[1].status = 1; // ON

    strcpy(devices[2].name, "Front Door Lock");
    devices[2].type = DOOR_LOCK;
    devices[2].status = 1; // ON

    device_count = 3; // 3 devices initialized
}

void list_devices() {
    printf("\nList of Smart Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s (%s) - Status: %s\n", 
               devices[i].name, 
               devices[i].type == LIGHT ? "Light" : devices[i].type == THERMOSTAT ? "Thermostat" : "Door Lock",
               devices[i].status ? "ON" : "OFF");
    }
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status; // Toggle status
            printf("%s is now %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void control_device(const char *name, int command) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            if (command == 0 || command == 1) {
                devices[i].status = command; // Set the status
                printf("%s is now %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            } else {
                printf("Invalid command! Use 0 for OFF or 1 for ON.\n");
            }
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void signal_handler(int signal) {
    printf("\nReceived interrupt signal %d. Exiting...\n", signal);
    exit(0);
}