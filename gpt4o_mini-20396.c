//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_DRONES 10

typedef struct {
    char name[50];
    int speed;
    int altitude;
    int direction; // 0-360 degrees
} Drone;

void initialize_drone(Drone *drone, const char *name) {
    strncpy(drone->name, name, sizeof(drone->name) - 1);
    drone->speed = 0;
    drone->altitude = 0;
    drone->direction = 0;
}

void show_drone_status(Drone *drone) {
    printf("Drone Name: %s\n", drone->name);
    printf("Speed: %d\n", drone->speed);
    printf("Altitude: %d\n", drone->altitude);
    printf("Direction: %d\n", drone->direction);
}

void set_speed(Drone *drone, int speed) {
    drone->speed = speed;
    printf("%s speed set to %d.\n", drone->name, speed);
}

void change_altitude(Drone *drone, int altitude) {
    drone->altitude = altitude;
    printf("%s altitude set to %d.\n", drone->name, altitude);
}

void change_direction(Drone *drone, int direction) {
    drone->direction = direction % 360; // Normalize to 0-359 degrees
    printf("%s direction set to %d degrees.\n", drone->name, drone->direction);
}

void execute_command(Drone *drones, int drone_index, const char *command) {
    int value;
    if (sscanf(command, "set speed %d", &value) == 1) {
        set_speed(&drones[drone_index], value);
    } else if (sscanf(command, "set altitude %d", &value) == 1) {
        change_altitude(&drones[drone_index], value);
    } else if (sscanf(command, "set direction %d", &value) == 1) {
        change_direction(&drones[drone_index], value);
    } else if (strcmp(command, "status") == 0) {
        show_drone_status(&drones[drone_index]);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    Drone drones[MAX_DRONES];
    char command[MAX_COMMAND_LENGTH];
    int drone_count = 0;
    int running = 1;
    
    printf("Welcome to Drone Remote Control!\n");

    // Initialize some drones
    initialize_drone(&drones[drone_count++], "Drone_1");
    initialize_drone(&drones[drone_count++], "Drone_2");
    initialize_drone(&drones[drone_count++], "Drone_3");

    while (running) {
        printf("Enter command (e.g., 'set speed 10', 'status', 'exit'): ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            // Remove newline character
            command[strcspn(command, "\n")] = 0;
            
            if (strcmp(command, "exit") == 0) {
                running = 0;
            } else {
                for (int i = 0; i < drone_count; i++) {
                    execute_command(drones, i, command);
                }
            }
        }
        // Small delay for readability
        usleep(100000); // 0.1 second
    }

    printf("Exiting Drone Remote Control.\n");
    return 0;
}