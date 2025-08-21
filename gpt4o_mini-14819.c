//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LEN 100
#define DEFAULT_ALTITUDE 100

typedef struct {
    int altitude;
    int speed;
    int battery;
} Drone;

void initialize_drone(Drone* drone) {
    drone->altitude = DEFAULT_ALTITUDE;
    drone->speed = 0;
    drone->battery = 100; // Battery percentage from 0 to 100
}

void print_drone_status(Drone* drone) {
    printf("Drone Status:\n");
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Speed: %d m/s\n", drone->speed);
    printf("Battery: %d%%\n", drone->battery);
}

void take_off(Drone* drone) {
    if (drone->battery > 10) {
        drone->altitude = DEFAULT_ALTITUDE;
        drone->battery -= 10;
        printf("Drone took off. Altitude set to %d meters.\n", drone->altitude);
    } else {
        printf("Not enough battery to take off!\n");
    }
}

void land(Drone* drone) {
    drone->altitude = 0;
    printf("Drone has landed.\n");
}

void change_speed(Drone* drone, int speed) {
    if (speed >= 0 && speed <= 20) {
        drone->speed = speed;
        printf("Drone speed changed to %d m/s.\n", drone->speed);
    } else {
        printf("Invalid speed. Please set a speed between 0 and 20 m/s.\n");
    }
}

void battery_status(Drone* drone) {
    if (drone->battery <= 0) {
        printf("Battery critically low. Return to base immediately!\n");
    } else {
        printf("Battery is at %d%%.\n", drone->battery);
    }
}

void execute_command(Drone* drone, char* command) {
    if (strcmp(command, "takeoff") == 0) {
        take_off(drone);
    } else if (strcmp(command, "land") == 0) {
        land(drone);
    } else if (strncmp(command, "speed", 5) == 0) {
        int new_speed = atoi(command + 6);
        change_speed(drone, new_speed);
    } else if (strcmp(command, "status") == 0) {
        print_drone_status(drone);
    } else if (strcmp(command, "battery") == 0) {
        battery_status(drone);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    Drone my_drone;
    initialize_drone(&my_drone);

    char command[MAX_COMMAND_LEN];

    printf("Welcome to the Drone Remote Control System!\n");
    printf("Available commands: takeoff, land, speed <0-20>, status, battery, exit\n");

    while (1) {
        printf("Enter command: ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove trailing newline
            if (strcmp(command, "exit") == 0) {
                printf("Exiting the remote control system.\n");
                break;
            }
            execute_command(&my_drone, command);
        }
    }

    return 0;
}