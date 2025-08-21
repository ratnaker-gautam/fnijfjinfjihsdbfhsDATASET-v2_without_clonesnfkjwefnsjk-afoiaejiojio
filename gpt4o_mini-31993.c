//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Definitions for smart devices
#define LIGHT_ON 1
#define LIGHT_OFF 0

#define THERMOSTAT_SET 1
#define THERMOSTAT_UNSET 0

#define DOOR_LOCKED 1
#define DOOR_UNLOCKED 0

// Device Status Structs
typedef struct {
    char name[30];
    int light_status;
} SmartLight;

typedef struct {
    char name[30];
    int thermostat_status;
    int desired_temperature;
} SmartThermostat;

typedef struct {
    char name[30];
    int door_status;
} SmartLock;

// Functions declaration
void manageLight(SmartLight *light, int status);
void manageThermostat(SmartThermostat *thermostat, int status, int temp);
void manageLock(SmartLock *lock, int status);
void printDeviceStatus(SmartLight *light, SmartThermostat *thermostat, SmartLock *lock);

// Main function
int main() {
    SmartLight livingRoomLight = {"Living Room Light", LIGHT_OFF};
    SmartThermostat mainThermostat = {"Main Thermostat", THERMOSTAT_UNSET, 22};
    SmartLock frontDoorLock = {"Front Door Lock", DOOR_UNLOCKED};

    char command[50];
    while (1) {
        printf("Enter command (or 'exit' to quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "light on") == 0) {
            manageLight(&livingRoomLight, LIGHT_ON);
        } else if (strcmp(command, "light off") == 0) {
            manageLight(&livingRoomLight, LIGHT_OFF);
        } else if (strcmp(command, "thermostat set") == 0) {
            int temp;
            printf("Enter desired temperature: ");
            scanf("%d", &temp);
            manageThermostat(&mainThermostat, THERMOSTAT_SET, temp);
            // Consume the remaining newline
            while (getchar() != '\n');
        } else if (strcmp(command, "thermostat unset") == 0) {
            manageThermostat(&mainThermostat, THERMOSTAT_UNSET, 0);
        } else if (strcmp(command, "lock") == 0) {
            manageLock(&frontDoorLock, DOOR_LOCKED);
        } else if (strcmp(command, "unlock") == 0) {
            manageLock(&frontDoorLock, DOOR_UNLOCKED);
        } else if (strcmp(command, "status") == 0) {
            printDeviceStatus(&livingRoomLight, &mainThermostat, &frontDoorLock);
        } else {
            printf("Invalid command!\n");
        }
    }

    printf("Exiting Smart Home Control. Goodbye!\n");
    return 0;
}

// Function implementations
void manageLight(SmartLight *light, int status) {
    light->light_status = status;
    printf("%s is now %s.\n", light->name, status == LIGHT_ON ? "ON" : "OFF");
}

void manageThermostat(SmartThermostat *thermostat, int status, int temp) {
    thermostat->thermostat_status = status;
    if (status == THERMOSTAT_SET) {
        thermostat->desired_temperature = temp;
        printf("%s is set to %d degrees.\n", thermostat->name, temp);
    } else {
        printf("%s is unset.\n", thermostat->name);
    }
}

void manageLock(SmartLock *lock, int status) {
    lock->door_status = status;
    printf("%s is now %s.\n", lock->name, status == DOOR_LOCKED ? "LOCKED" : "UNLOCKED");
}

void printDeviceStatus(SmartLight *light, SmartThermostat *thermostat, SmartLock *lock) {
    printf("\n--- Device Status ---\n");
    printf("%s: %s\n", light->name, light->light_status == LIGHT_ON ? "ON" : "OFF");
    if (thermostat->thermostat_status == THERMOSTAT_SET) {
        printf("%s: Set to %d degrees\n", thermostat->name, thermostat->desired_temperature);
    } else {
        printf("%s: UNSET\n", thermostat->name);
    }
    printf("%s: %s\n", lock->name, lock->door_status == DOOR_LOCKED ? "LOCKED" : "UNLOCKED");
    printf("---------------------\n\n");
}