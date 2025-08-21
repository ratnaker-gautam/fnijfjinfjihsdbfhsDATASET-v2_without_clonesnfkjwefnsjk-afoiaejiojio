//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define BUFFER_SIZE 256

typedef struct {
    char name[50];
    int status; // 0: off, 1: on
} Device;

Device lights[MAX_DEVICES];
Device security[MAX_DEVICES];
Device thermostat;

int total_lights = 0;
int total_security = 0;

void initialize_devices() {
    // Initialize lights
    for (int i = 0; i < MAX_DEVICES; i++) {
        sprintf(lights[i].name, "Light %d", i + 1);
        lights[i].status = 0; // all lights off initially
    }

    // Initialize security devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        sprintf(security[i].name, "Security Camera %d", i + 1);
        security[i].status = 0; // all security cameras off
    }

    sprintf(thermostat.name, "Thermostat");
    thermostat.status = 22; // default thermostat set to 22 degrees Celsius
}

void toggle_light(int light_index) {
    if (light_index >= 0 && light_index < total_lights) {
        lights[light_index].status = !lights[light_index].status;
        printf("%s is now %s\n", lights[light_index].name, lights[light_index].status ? "ON" : "OFF");
    } else {
        printf("Invalid light index!\n");
    }
}

void toggle_security(int security_index) {
    if (security_index >= 0 && security_index < total_security) {
        security[security_index].status = !security[security_index].status;
        printf("%s is now %s\n", security[security_index].name, security[security_index].status ? "ONLINE" : "OFFLINE");
    } else {
        printf("Invalid security camera index!\n");
    }
}

void set_thermostat(int temperature) {
    thermostat.status = temperature;
    printf("%s is set to %d degrees Celsius\n", thermostat.name, thermostat.status);
}

void show_status() {
    printf("\n=== Smart Home Devices Status ===\n");
    for (int i = 0; i < total_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].status ? "ON" : "OFF");
    }
    for (int i = 0; i < total_security; i++) {
        printf("%s: %s\n", security[i].name, security[i].status ? "ONLINE" : "OFFLINE");
    }
    printf("%s: %d degrees Celsius\n", thermostat.name, thermostat.status);
}

int main() {
    char command[BUFFER_SIZE];
    int index, temperature;

    // Initialize devices
    total_lights = 3; // let's just assume we have 3 lights
    total_security = 2; // and 2 security cameras
    initialize_devices();

    printf("Welcome to the Smart Home Automation System!\n");
    printf("Commands:\n");
    printf("1. toggle light <index>\n");
    printf("2. toggle security <index>\n");
    printf("3. set thermostat <temperature>\n");
    printf("4. status\n");
    printf("5. exit\n");

    while (1) {
        printf("\nEnter command: ");
        if (!fgets(command, sizeof(command), stdin)) {
            break; // if there is an input error
        }

        if (strncmp(command, "toggle light", 12) == 0) {
            sscanf(command + 13, "%d", &index);
            toggle_light(index - 1);
        } else if (strncmp(command, "toggle security", 15) == 0) {
            sscanf(command + 16, "%d", &index);
            toggle_security(index - 1);
        } else if (strncmp(command, "set thermostat", 15) == 0) {
            sscanf(command + 16, "%d", &temperature);
            set_thermostat(temperature);
        } else if (strncmp(command, "status", 6) == 0) {
            show_status();
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting Smart Home Automation System. Goodbye!\n");
            break;
        } else {
            printf("Invalid command! Try again.\n");
        }
    }

    return 0;
}