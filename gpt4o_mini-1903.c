//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 100

typedef enum {
    LIGHT,
    THERMOSTAT,
    SECURITY_CAMERA,
    DOOR_LOCK
} DeviceType;

typedef struct {
    char name[30];
    DeviceType type;
    int status; // 1 for ON, 0 for OFF
    float temperature; // used for thermostat
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char* name, DeviceType type) {
    if (device_count >= MAX_DEVICES) {
        printf("Maximum device limit reached.\n");
        return;
    }
    strncpy(devices[device_count].name, name, sizeof(devices[device_count].name)-1);
    devices[device_count].type = type;
    devices[device_count].status = 0; // initially OFF
    devices[device_count].temperature = 0.0;
    device_count++;
    printf("Added device: %s\n", name);
}

void toggle_device(const char* name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status;
            printf("%s is now %s.\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void set_temperature(const char* name, float temperature) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0 && devices[i].type == THERMOSTAT) {
            devices[i].temperature = temperature;
            printf("Set temperature of %s to %.2f°C.\n", devices[i].name, temperature);
            return;
        }
    }
    printf("Thermostat %s not found.\n", name);
}

void display_status() {
    printf("\nCurrent Device Status:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s [%s]: %s\n", devices[i].name,
               (devices[i].type == LIGHT) ? "Light" :
               (devices[i].type == THERMOSTAT) ? "Thermostat" :
               (devices[i].type == SECURITY_CAMERA) ? "Security Camera" : "Door Lock",
               devices[i].status ? "ON" : "OFF");
        if (devices[i].type == THERMOSTAT) {
            printf("   Temperature set to: %.2f°C\n", devices[i].temperature);
        }
    }
}

void activate_security_camera() {
    for (int i = 0; i < device_count; i++) {
        if (devices[i].type == SECURITY_CAMERA) {
            devices[i].status = 1;
            printf("%s activated for monitoring.\n", devices[i].name);
            return;
        }
    }
    printf("No Security Camera found.\n");
}

void nightly_routine() {
    printf("\nActivating nightly routine...\n");
    for (int i = 0; i < device_count; i++) {
        if (devices[i].type == LIGHT) {
            devices[i].status = 1;
            printf("%s lights turned ON.\n", devices[i].name);
        }
    }
    
    activate_security_camera();
}

void morning_routine() {
    printf("\nActivating morning routine...\n");
    for (int i = 0; i < device_count; i++) {
        if (devices[i].type == LIGHT) {
            devices[i].status = 0;
            printf("%s lights turned OFF.\n", devices[i].name);
        }
    }
    
    for (int i = 0; i < device_count; i++) {
        if (devices[i].type == THERMOSTAT) {
            set_temperature(devices[i].name, 22.0);
        }
    }
}

void device_control_interface() {
    int choice;
    char name[30];
    float temp;

    do {
        printf("\nSmart Home Control Interface\n");
        printf("1. Add Device\n");
        printf("2. Toggle Device\n");
        printf("3. Set Thermostat Temperature\n");
        printf("4. Display Status\n");
        printf("5. Nightly Routine\n");
        printf("6. Morning Routine\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter device name: ");
                scanf("%s", name);
                int device_type;
                printf("Enter device type (0: Light, 1: Thermostat, 2: Security Camera, 3: Door Lock): ");
                scanf("%d", &device_type);
                add_device(name, device_type);
                break;

            case 2:
                printf("Enter device name to toggle: ");
                scanf("%s", name);
                toggle_device(name);
                break;

            case 3:
                printf("Enter thermostat name: ");
                scanf("%s", name);
                printf("Enter temperature: ");
                scanf("%f", &temp);
                set_temperature(name, temp);
                break;

            case 4:
                display_status();
                break;

            case 5:
                nightly_routine();
                break;

            case 6:
                morning_routine();
                break;

            case 0:
                printf("Exiting Smart Home Control System.\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);
}

int main() {
    // Adding sample devices to the smart home system
    add_device("Living Room Light", LIGHT);
    add_device("Bedroom Light", LIGHT);
    add_device("Thermostat", THERMOSTAT);
    add_device("Front Door Lock", DOOR_LOCK);
    add_device("Outdoor Security Camera", SECURITY_CAMERA);

    device_control_interface();
    return 0;
}