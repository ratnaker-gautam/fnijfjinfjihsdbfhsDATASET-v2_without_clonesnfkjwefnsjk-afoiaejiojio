//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    float altitude;
    float latitude;
    float longitude;
    float speed;
    char status[20];
} Drone;

// Function prototypes
void initializeDrone(Drone *drone);
void takeOff(Drone *drone);
void land(Drone *drone);
void moveDrone(Drone *drone, float latitude, float longitude, float speed);
void displayDroneStatus(Drone *drone);
void emergencyStop(Drone *drone);

int main() {
    Drone drone;
    char command[MAX_COMMAND_LENGTH];

    initializeDrone(&drone);

    printf("Drone Remote Control System\n");
    printf("Use the following commands:\n");
    printf("  takeoff - to take off\n");
    printf("  land - to land the drone\n");
    printf("  move <latitude> <longitude> <speed> - to move the drone\n");
    printf("  status - to display the drone's status\n");
    printf("  stop - to emergency stop the drone\n");
    printf("  exit - to quit the program\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
            takeOff(&drone);
        } else if (strcmp(command, "land") == 0) {
            land(&drone);
        } else if (strncmp(command, "move", 4) == 0) {
            float lat, lon, speed;
            if (sscanf(command + 5, "%f %f %f", &lat, &lon, &speed) == 3) {
                moveDrone(&drone, lat, lon, speed);
            } else {
                printf("Invalid command format. Use: move <latitude> <longitude> <speed>\n");
            }
        } else if (strcmp(command, "status") == 0) {
            displayDroneStatus(&drone);
        } else if (strcmp(command, "stop") == 0) {
            emergencyStop(&drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program...\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}

void initializeDrone(Drone *drone) {
    drone->altitude = 0.0;
    drone->latitude = 0.0;
    drone->longitude = 0.0;
    drone->speed = 0.0;
    strcpy(drone->status, "disarmed");
}

void takeOff(Drone *drone) {
    if (strcmp(drone->status, "disarmed") == 0) {
        drone->altitude = 100.0; // example altitude
        strcpy(drone->status, "flying");
        printf("Drone has taken off to altitude: %.2f meters\n", drone->altitude);
    } else {
        printf("Drone is already in flight.\n");
    }
}

void land(Drone *drone) {
    if (strcmp(drone->status, "flying") == 0) {
        drone->altitude = 0.0;
        strcpy(drone->status, "disarmed");
        printf("Drone has landed safely.\n");
    } else {
        printf("Drone is not flying.\n");
    }
}

void moveDrone(Drone *drone, float latitude, float longitude, float speed) {
    if (strcmp(drone->status, "flying") == 0) {
        drone->latitude = latitude;
        drone->longitude = longitude;
        drone->speed = speed;
        printf("Drone moving to Latitude: %.2f, Longitude: %.2f at Speed: %.2f m/s\n", latitude, longitude, speed);
    } else {
        printf("Drone must be flying to move!\n");
    }
}

void displayDroneStatus(Drone *drone) {
    printf("Drone Status:\n");
    printf("  Altitude: %.2f meters\n", drone->altitude);
    printf("  Latitude: %.2f\n", drone->latitude);
    printf("  Longitude: %.2f\n", drone->longitude);
    printf("  Speed: %.2f m/s\n", drone->speed);
    printf("  Status: %s\n", drone->status);
}

void emergencyStop(Drone *drone) {
    if (strcmp(drone->status, "flying") == 0) {
        strcpy(drone->status, "disarmed");
        drone->altitude = 0.0; // Assume emergency stop forces landing
        printf("Emergency stop activated! Drone has landed.\n");
    } else {
        printf("Drone is not flying, nothing to stop.\n");
    }
}