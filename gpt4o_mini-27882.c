//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants for various home status
#define MAX_DEVICES 10

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[50];
    State state;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

// Function prototypes
void initialize_devices();
void list_devices();
void toggle_device(const char *name);
void set_thermostat(int temperature);
void activate_security_system();
void deactivate_security_system();

int main() {
    char command[100];
    int temperature;

    initialize_devices();

    printf("Welcome to Smart Home Automation System\n");
    printf("Commands:\n");
    printf("1. list\n");
    printf("2. toggle [device_name]\n");
    printf("3. set thermostat [temperature]\n");
    printf("4. activate security\n");
    printf("5. deactivate security\n");
    printf("6. exit\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "list") == 0) {
            list_devices();
        } else if (strncmp(command, "toggle ", 7) == 0) {
            toggle_device(command + 7);
        } else if (sscanf(command, "set thermostat %d", &temperature) == 1) {
            set_thermostat(temperature);
        } else if (strcmp(command, "activate security") == 0) {
            activate_security_system();
        } else if (strcmp(command, "deactivate security") == 0) {
            deactivate_security_system();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Automation System.\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    return 0;
}

void initialize_devices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].state = OFF;
    strcpy(devices[1].name, "Kitchen Light");
    devices[1].state = OFF;
    strcpy(devices[2].name, "Bedroom Light");
    devices[2].state = OFF;
    strcpy(devices[3].name, "Thermostat");
    devices[3].state = OFF; // Thermostat initially OFF
    strcpy(devices[4].name, "Security System");
    devices[4].state = OFF;

    device_count = 5; // Total devices initialized
}

void list_devices() {
    printf("\nDevices Status:\n");
    for (int i = 0; i < device_count; i++) {
        printf(" - %s: %s\n", devices[i].name, devices[i].state == OFF ? "OFF" : "ON");
    }
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            printf("%s is now %s.\n", devices[i].name, devices[i].state == OFF ? "OFF" : "ON");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void set_thermostat(int temperature) {
    if (devices[3].state == OFF) {
        devices[3].state = ON;
        printf("Thermostat turned ON. Setting temperature to %d°C.\n", temperature);
    } else {
        printf("Thermostat is currently ON. Adjusting temperature to %d°C.\n", temperature);
    }
}

void activate_security_system() {
    devices[4].state = ON;
    printf("Security System activated. Monitoring is ON.\n");
}

void deactivate_security_system() {
    devices[4].state = OFF;
    printf("Security System deactivated. Monitoring is OFF.\n");
}