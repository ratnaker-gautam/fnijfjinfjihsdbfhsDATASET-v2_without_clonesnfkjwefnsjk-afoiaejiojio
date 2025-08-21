//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

typedef enum {
    HOVER,
    TAKE_OFF,
    LAND,
    MOVE_FORWARD,
    MOVE_BACKWARD,
    TURN_LEFT,
    TURN_RIGHT,
    QUIT
} Command;

typedef struct {
    float altitude;
    float position_x;
    float position_y;
    float heading; // in degrees
} Drone;

void print_drone_status(Drone *drone) {
    printf("Current Status:\n");
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Position: (%.2f, %.2f)\n", drone->position_x, drone->position_y);
    printf("Heading: %.2f degrees\n\n", drone->heading);
}

Command parse_command(const char *input) {
    if (strcmp(input, "h") == 0) return HOVER;
    if (strcmp(input, "takeoff") == 0) return TAKE_OFF;
    if (strcmp(input, "land") == 0) return LAND;
    if (strcmp(input, "forward") == 0) return MOVE_FORWARD;
    if (strcmp(input, "backward") == 0) return MOVE_BACKWARD;
    if (strcmp(input, "left") == 0) return TURN_LEFT;
    if (strcmp(input, "right") == 0) return TURN_RIGHT;
    if (strcmp(input, "quit") == 0) return QUIT;
    return HOVER; // Default action
}

void execute_command(Drone *drone, Command command) {
    switch (command) {
        case TAKE_OFF:
            if (drone->altitude == 0) {
                printf("Taking off...\n");
                drone->altitude = 10.0; // Example take-off altitude
            } else {
                printf("Drone already airborne.\n");
            }
            break;
        case LAND:
            if (drone->altitude > 0) {
                printf("Landing...\n");
                drone->altitude = 0;
            } else {
                printf("Drone is already on the ground.\n");
            }
            break;
        case MOVE_FORWARD:
            if (drone->altitude > 0) {
                printf("Moving forward...\n");
                drone->position_y += 1.0; // Move forward by 1 meter
            } else {
                printf("Drone is grounded. Take off first.\n");
            }
            break;
        case MOVE_BACKWARD:
            if (drone->altitude > 0) {
                printf("Moving backward...\n");
                drone->position_y -= 1.0; // Move backward by 1 meter
            } else {
                printf("Drone is grounded. Take off first.\n");
            }
            break;
        case TURN_LEFT:
            if (drone->altitude > 0) {
                printf("Turning left...\n");
                drone->heading -= 15.0; // Turn left by 15 degrees
                if (drone->heading < 0) drone->heading += 360;
            } else {
                printf("Drone is grounded. Take off first.\n");
            }
            break;
        case TURN_RIGHT:
            if (drone->altitude > 0) {
                printf("Turning right...\n");
                drone->heading += 15.0; // Turn right by 15 degrees
                if (drone->heading >= 360) drone->heading -= 360;
            } else {
                printf("Drone is grounded. Take off first.\n");
            }
            break;
        case HOVER:
        default:
            printf("Hovering in place...\n");
            break;
    }
    print_drone_status(drone);
}

int main() {
    Drone my_drone = {0, 0, 0, 0};
    char command_input[MAX_COMMAND_LENGTH];

    printf("Welcome to the Drone Remote Control Simulator!\n");

    while (1) {
        printf("Enter command (takeoff, land, forward, backward, left, right, h for hover, quit): ");
        fgets(command_input, MAX_COMMAND_LENGTH, stdin);
        command_input[strcspn(command_input, "\n")] = '\0'; // Trim newline

        Command command = parse_command(command_input);
        if (command == QUIT) {
            printf("Exiting the simulator. Goodbye!\n");
            break;
        }
        execute_command(&my_drone, command);
        sleep(1); // Add a delay to mimic real-time control
    }

    return 0;
}