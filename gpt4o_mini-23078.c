//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 20

typedef enum {
    OFF,
    ON
} DeviceStatus;

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    DeviceStatus status;
} Light;

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    int temperature; // in Celsius
} Thermostat;

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    DeviceStatus status;
} DoorLock;

typedef struct {
    Light lights[MAX_DEVICES];
    Thermostat thermostat;
    DoorLock doorLock;
    int numLights;
} SmartHome;

void initializeSmartHome(SmartHome *home) {
    home->numLights = 0;
    home->thermostat.temperature = 22; // Default temperature
    strcpy(home->doorLock.name, "Front Door");
    home->doorLock.status = OFF; // Locked
}

void addLight(SmartHome *home, const char *name) {
    if (home->numLights < MAX_DEVICES) {
        strcpy(home->lights[home->numLights].name, name);
        home->lights[home->numLights].status = OFF;
        home->numLights++;
    } else {
        printf("Cannot add more lights, maximum reached!\n");
    }
}

void controlLight(SmartHome *home, const char *name, DeviceStatus status) {
    for (int i = 0; i < home->numLights; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            home->lights[i].status = status;
            printf("%s is now %s\n", name, status == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light %s not found\n", name);
}

void setThermostat(SmartHome *home, int temperature) {
    home->thermostat.temperature = temperature;
    printf("Thermostat set to %d degrees Celsius\n", temperature);
}

void controlDoorLock(SmartHome *home, DeviceStatus status) {
    home->doorLock.status = status;
    printf("%s is now %s\n", home->doorLock.name, status == ON ? "unlocked" : "locked");
}

void printStatus(SmartHome *home) {
    printf("Smart Home Status:\n");
    
    printf("Lights:\n");
    for (int i = 0; i < home->numLights; i++) {
        printf(" - %s: %s\n", home->lights[i].name, home->lights[i].status == ON ? "ON" : "OFF");
    }
    
    printf("Thermostat: %d degrees Celsius\n", home->thermostat.temperature);
    
    printf("Door lock: %s\n", home->doorLock.status == ON ? "Unlocked" : "Locked");
}

int main() {
    SmartHome myHome;
    initializeSmartHome(&myHome);
    
    addLight(&myHome, "Living Room");
    addLight(&myHome, "Bedroom");
    addLight(&myHome, "Kitchen");
    
    char command[50];
    int temperature;

    while (1) {
        printf("\nEnter command (light <name> <on/off>, thermostat <temp>, lock <on/off>, status, exit): ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "light", 5) == 0) {
            char lightName[DEVICE_NAME_LENGTH];
            char lightAction[4];
            sscanf(command + 6, "%s %s", lightName, lightAction);
            controlLight(&myHome, lightName, (strcmp(lightAction, "on") == 0) ? ON : OFF);
        } else if (strncmp(command, "thermostat", 10) == 0) {
            sscanf(command + 11, "%d", &temperature);
            setThermostat(&myHome, temperature);
        } else if (strncmp(command, "lock", 4) == 0) {
            char lockAction[4];
            sscanf(command + 5, "%s", lockAction);
            controlDoorLock(&myHome, (strcmp(lockAction, "on") == 0) ? ON : OFF);
        } else if (strncmp(command, "status", 6) == 0) {
            printStatus(&myHome);
        } else if (strncmp(command, "exit", 4) == 0) {
            break;
        } else {
            printf("Unknown command\n");
        }
    }
    
    return 0;
}