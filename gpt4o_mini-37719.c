//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_DRONE_NAME_LENGTH 20

typedef struct Drone {
    char name[MAX_DRONE_NAME_LENGTH];
    float altitude;
    float speed;
    float direction; // in degrees
} Drone;

void initialize_drone(Drone *drone, const char *name) {
    strncpy(drone->name, name, MAX_DRONE_NAME_LENGTH);
    drone->altitude = 0.0;
    drone->speed = 0.0;
    drone->direction = 0.0;
}

void take_off(Drone *drone) {
    printf("%s is taking off...\n", drone->name);
    drone->altitude = 100.0; // Default altitude on take off
    printf("%s has taken off to an altitude of %.2f meters.\n", drone->name, drone->altitude);
}

void land(Drone *drone) {
    printf("%s is landing...\n", drone->name);
    drone->altitude = 0.0; // Land the drone
    printf("%s has landed safely.\n", drone->name);
}

void set_speed(Drone *drone, float speed) {
    if (speed < 0) {
        printf("Speed cannot be negative. Please enter a valid speed.\n");
        return;
    }
    drone->speed = speed;
    printf("%s is now flying at a speed of %.2f m/s.\n", drone->name, drone->speed);
}

void change_direction(Drone *drone, float angle) {
    drone->direction += angle;
    if (drone->direction >= 360) {
        drone->direction -= 360;
    } else if (drone->direction < 0) {
        drone->direction += 360;
    }
    printf("%s is now heading at %.2f degrees.\n", drone->name, drone->direction);
}

void hover(Drone *drone) {
    printf("%s is hovering at an altitude of %.2f meters and speed of %.2f m/s.\n", drone->name, drone->altitude, drone->speed);
}

void display_status(const Drone *drone) {
    printf("\n---- Drone Status ----\n");
    printf("Name: %s\n", drone->name);
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Speed: %.2f m/s\n", drone->speed);
    printf("Direction: %.2f degrees\n", drone->direction);
    printf("----------------------\n");
}

void get_user_command(char *command) {
    printf("Enter a command for the drone (take off, land, set speed, change direction, hover, status, exit): ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);
    command[strcspn(command, "\n")] = 0; // Remove trailing newline
}

void execute_command(Drone *drone, const char *command) {
    if (strcmp(command, "take off") == 0) {
        take_off(drone);
    } else if (strcmp(command, "land") == 0) {
        land(drone);
    } else if (strncmp(command, "set speed", 9) == 0) {
        float speed = atof(command + 10);
        set_speed(drone, speed);
    } else if (strncmp(command, "change direction", 16) == 0) {
        float angle = atof(command + 17);
        change_direction(drone, angle);
    } else if (strcmp(command, "hover") == 0) {
        hover(drone);
    } else if (strcmp(command, "status") == 0) {
        display_status(drone);
    } else if (strcmp(command, "exit") == 0) {
        printf("Exiting drone controller...\n");
        exit(0);
    } else {
        printf("Unknown command. Please try again.\n");
    }
}

int main() {
    Drone my_drone;
    char command[MAX_COMMAND_LENGTH];

    initialize_drone(&my_drone, "SkyMaster");

    while (1) {
        get_user_command(command);
        execute_command(&my_drone, command);
        usleep(500000); // Sleep for half a second for better user interaction
    }

    return 0;
}