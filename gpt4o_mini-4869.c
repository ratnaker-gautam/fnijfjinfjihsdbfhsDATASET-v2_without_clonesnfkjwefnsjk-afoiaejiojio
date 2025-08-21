//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10

typedef struct {
    char name[30];
    int status; // 0 for OFF, 1 for ON
} Device;

Device smartHome[MAX_DEVICES];
int device_count = 0;

void initializeDevices() {
    snprintf(smartHome[0].name, sizeof(smartHome[0].name), "Living Room Light");
    snprintf(smartHome[1].name, sizeof(smartHome[1].name), "Kitchen Light");
    snprintf(smartHome[2].name, sizeof(smartHome[2].name), "Thermostat");
    snprintf(smartHome[3].name, sizeof(smartHome[3].name), "Security Camera");
    snprintf(smartHome[4].name, sizeof(smartHome[4].name), "Bedroom Fan");
    
    for(int i = 0; i < 5; i++) {
        smartHome[i].status = 0;
    }
    device_count = 5;
}

void displayDevices() {
    printf("Smart Home Devices:\n");
    for(int i = 0; i < device_count; i++) {
        printf("%d. %s - %s\n", i + 1, smartHome[i].name, 
            smartHome[i].status ? "ON" : "OFF");
    }
}

void toggleDevice(int index) {
    if(index >= 0 && index < device_count) {
        smartHome[index].status = !smartHome[index].status;
        printf("%s is now %s\n", smartHome[index].name, 
            smartHome[index].status ? "ON" : "OFF");
    } else {
        printf("Invalid device index.\n");
    }
}

void setThermostat(int temperature) {
    if(temperature < 60 || temperature > 80) {
        printf("Temperature out of range (60-80).\n");
        return;
    }
    printf("Thermostat set to %d°F\n", temperature);
}

void securityAlert() {
    printf("Security alert! Camera detection activated.\n");
    sleep(2);
    printf("Checking for any breaches...\n");
    sleep(2);
    printf("All systems clear.\n");
}

void interpretCommand(char *command) {
    if (strcmp(command, "list") == 0) {
        displayDevices();
    } else if (strncmp(command, "toggle", 6) == 0) {
        int index = atoi(command + 7) - 1;
        toggleDevice(index);
    } else if (strncmp(command, "set temp", 8) == 0) {
        int temperature = atoi(command + 9);
        setThermostat(temperature);
    } else if (strcmp(command, "security") == 0) {
        securityAlert();
    } else {
        printf("Unknown command. Available commands: list, toggle <N>, set temp <temp>, security.\n");
    }
}

int main() {
    char command[50];
    
    initializeDevices();
    printf("Welcome to Smart Home Automation!\n");
    
    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if(strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation. Goodbye!\n");
            break;
        }

        interpretCommand(command);
    }
    
    return 0;
}