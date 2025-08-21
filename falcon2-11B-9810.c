//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 20

void takeoff() {
    printf("Taking off...\n");
    sleep(3);
    printf("Drone is now in the air!\n");
}

void land() {
    printf("Landing...\n");
    sleep(3);
    printf("Drone has landed safely.\n");
}

void move_forward() {
    printf("Moving forward...\n");
    sleep(3);
    printf("Drone is moving forward.\n");
}

void move_backward() {
    printf("Moving backward...\n");
    sleep(3);
    printf("Drone is moving backward.\n");
}

void turn_left() {
    printf("Turning left...\n");
    sleep(3);
    printf("Drone is turning left.\n");
}

void turn_right() {
    printf("Turning right...\n");
    sleep(3);
    printf("Drone is turning right.\n");
}

void display_status() {
    printf("Current status:\n");
    printf("  Altitude: 0 ft\n");
    printf("  Battery: 100%\n");
    printf("  Location: 0.0, 0.0\n");
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strncmp(command, "takeoff", MAX_COMMAND_LENGTH) == 0) {
            takeoff();
        } else if (strncmp(command, "land", MAX_COMMAND_LENGTH) == 0) {
            land();
        } else if (strncmp(command, "move_forward", MAX_COMMAND_LENGTH) == 0) {
            move_forward();
        } else if (strncmp(command, "move_backward", MAX_COMMAND_LENGTH) == 0) {
            move_backward();
        } else if (strncmp(command, "turn_left", MAX_COMMAND_LENGTH) == 0) {
            turn_left();
        } else if (strncmp(command, "turn_right", MAX_COMMAND_LENGTH) == 0) {
            turn_right();
        } else {
            printf("Unknown command.\n");
        }

        display_status();
    }

    return 0;
}