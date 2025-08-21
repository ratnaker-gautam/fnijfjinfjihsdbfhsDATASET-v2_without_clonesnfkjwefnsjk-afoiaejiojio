//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 50
#define BATTERY_CAPACITY 100
#define NUM_MOVES 5

typedef struct {
    int battery_level;
    bool connected;
} Drone;

void initialize_drone(Drone *drone) {
    drone->battery_level = BATTERY_CAPACITY;
    drone->connected = false;
}

void connect_drone(Drone *drone) {
    if (drone->connected) {
        printf("Drone is already connected.\n");
    } else {
        drone->connected = true;
        printf("Drone connected successfully.\n");
    }
}

void disconnect_drone(Drone *drone) {
    if (drone->connected) {
        drone->connected = false;
        printf("Drone disconnected successfully.\n");
    } else {
        printf("Drone is not connected.\n");
    }
}

void check_battery(Drone *drone) {
    printf("Battery Level: %d%%\n", drone->battery_level);
    if (drone->battery_level < 20) {
        printf("Warning: Battery is low!\n");
    }
}

void take_off(Drone *drone) {
    if (!drone->connected) {
        printf("Please connect the drone first.\n");
        return;
    }
    if (drone->battery_level <= 0) {
        printf("Battery is too low to take off.\n");
        return;
    }
    printf("Drone taking off...\n");
    drone->battery_level -= 10; // Battery consumption for take-off
}

void land(Drone *drone) {
    if (!drone->connected) {
        printf("Please connect the drone first.\n");
        return;
    }
    printf("Drone landing...\n");
    // Landing does not consume battery
}

void move_drone(const char *direction, Drone *drone) {
    if (!drone->connected) {
        printf("Please connect the drone first.\n");
        return;
    }
    if (drone->battery_level <= 0) {
        printf("Battery is too low to move.\n");
        return;
    }
    printf("Drone moving %s...\n", direction);
    drone->battery_level -= 5; // Battery consumption for movement
}

int main() {
    Drone drone;
    initialize_drone(&drone);

    char command[MAX_COMMAND_LENGTH];

    while (true) {
        printf("\nDrone Remote Control\n");
        printf("Commands: connect, disconnect, takeoff, land, move <direction>, battery, exit\n");
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = '\0'; // remove trailing newline

        if (strcmp(command, "connect") == 0) {
            connect_drone(&drone);
        } else if (strcmp(command, "disconnect") == 0) {
            disconnect_drone(&drone);
        } else if (strcmp(command, "takeoff") == 0) {
            take_off(&drone);
        } else if (strcmp(command, "land") == 0) {
            land(&drone);
        } else if (strncmp(command, "move ", 5) == 0) {
            char *direction = command + 5;
            move_drone(direction, &drone);
        } else if (strcmp(command, "battery") == 0) {
            check_battery(&drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Drone Remote Control program. Goodbye!\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}