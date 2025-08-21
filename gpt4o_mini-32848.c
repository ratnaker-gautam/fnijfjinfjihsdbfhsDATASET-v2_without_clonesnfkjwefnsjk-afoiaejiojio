//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>

#define MAX_BUFFER_SIZE 1024
#define COMMAND_BUFFER_SIZE 256

// Structure to hold the drone parameters
struct Drone {
    int altitude;
    int battery_level;
    int speed;
    int is_landed;
};

// Function to initialize the drone
void initialize_drone(struct Drone *drone) {
    drone->altitude = 0;
    drone->battery_level = 100; // Battery starts at 100%
    drone->speed = 0;
    drone->is_landed = 1; // Start on the ground
}

// Function to check if the drone can take off
int can_take_off(struct Drone *drone) {
    return drone->battery_level > 20 && drone->is_landed;
}

// Function to take off
void take_off(struct Drone *drone) {
    if (can_take_off(drone)) {
        printf("Taking off... 🚀\n");
        drone->is_landed = 0;
        drone->altitude = 10; // Ascend to 10 meters
        drone->battery_level -= 10; // Cost of takeoff
        printf("Drone is now at %d meters altitude!\n", drone->altitude);
    } else {
        printf("Can't take off! Battery too low or already airborne!\n");
    }
}

// Function to land the drone
void land(struct Drone *drone) {
    if (!drone->is_landed) {
        printf("Landing... 🌍\n");
        drone->altitude = 0;
        drone->is_landed = 1;
        printf("Drone has safely landed!\n");
    } else {
        printf("Drone is already on the ground!\n");
    }
}

// Function to change speed
void change_speed(struct Drone *drone, int new_speed) {
    drone->speed = new_speed;
    printf("Drone speed set to %d m/s!\n", new_speed);
}

// Function to display the status of the drone
void drone_status(struct Drone *drone) {
    printf("----- Drone Status -----\n");
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Battery Level: %d%%\n", drone->battery_level);
    printf("Speed: %d m/s\n", drone->speed);
    printf("Is Landed: %s\n", drone->is_landed ? "Yes" : "No");
    printf("------------------------\n");
}

// Function to simulate sending command to the drone
void send_command(const char *command) {
    printf("Sending command: %s\n", command);
    // Simulate delay
    sleep(1);
    printf("Command '%s' executed successfully!\n", command);
}

int main() {
    struct Drone my_drone;
    char command[COMMAND_BUFFER_SIZE];

    initialize_drone(&my_drone);
    printf("Drone Remote Control Initialized! 🎮\n");

    while (1) {
        printf("Enter command (takeoff, land, speed <value>, status, exit): ");
        fgets(command, COMMAND_BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
            send_command("takeoff");
            take_off(&my_drone);
        } else if (strcmp(command, "land") == 0) {
            send_command("land");
            land(&my_drone);
        } else if (strncmp(command, "speed ", 6) == 0) {
            int new_speed = atoi(command + 6);
            if (new_speed < 0) {
                printf("Speed cannot be negative! 😱\n");
            } else {
                send_command("change speed");
                change_speed(&my_drone, new_speed);
            }
        } else if (strcmp(command, "status") == 0) {
            drone_status(&my_drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Drone Remote Control. Goodbye! 👋\n");
            break;
        } else {
            printf("Unknown command! Try again! 🤔\n");
        }
        printf("\n");
    }

    return 0;
}