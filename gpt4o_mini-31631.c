//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_LOG_LENGTH 200

typedef struct {
    float altitude;
    float x_position;
    float y_position;
    char log[MAX_LOG_LENGTH];
} Drone;

void initialize_drone(Drone* drone) {
    drone->altitude = 0;
    drone->x_position = 0;
    drone->y_position = 0;
    strcpy(drone->log, "Drone Initialized. Ready for flight!");
}

void update_drone_log(Drone* drone, const char* message) {
    strncat(drone->log, "\n", MAX_LOG_LENGTH - strlen(drone->log) - 1);
    strncat(drone->log, message, MAX_LOG_LENGTH - strlen(drone->log) - 1);
}

void take_off(Drone* drone) {
    drone->altitude += 5.0;
    update_drone_log(drone, "Drone has taken off!");
}

void land(Drone* drone) {
    if(drone->altitude > 0) {
        drone->altitude -= 5.0;
        update_drone_log(drone, "Drone is descending...");
    } else {
        update_drone_log(drone, "Drone is already on the ground!");
    }
}

void move_forward(Drone* drone) {
    drone->y_position += 1.0;
    update_drone_log(drone, "Drone moves forward!");
}

void move_backward(Drone* drone) {
    drone->y_position -= 1.0;
    update_drone_log(drone, "Drone moves backward!");
}

void move_left(Drone* drone) {
    drone->x_position -= 1.0;
    update_drone_log(drone, "Drone moves left!");
}

void move_right(Drone* drone) {
    drone->x_position += 1.0;
    update_drone_log(drone, "Drone moves right!");
}

void display_status(Drone* drone) {
    printf("Drone Status:\n");
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Position: (%.2f, %.2f)\n", drone->x_position, drone->y_position);
    printf("Log: %s\n", drone->log);
}

int main() {
    Drone myDrone;
    char command[MAX_COMMAND_LENGTH];

    initialize_drone(&myDrone);
    printf("Welcome to the Drone Simulator! Type 'help' for commands.\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "take off") == 0) {
            take_off(&myDrone);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
        } else if (strcmp(command, "forward") == 0) {
            move_forward(&myDrone);
        } else if (strcmp(command, "backward") == 0) {
            move_backward(&myDrone);
        } else if (strcmp(command, "left") == 0) {
            move_left(&myDrone);
        } else if (strcmp(command, "right") == 0) {
            move_right(&myDrone);
        } else if (strcmp(command, "status") == 0) {
            display_status(&myDrone);
        } else if (strcmp(command, "help") == 0) {
            printf("Available commands:\n");
            printf(" - take off\n");
            printf(" - land\n");
            printf(" - forward\n");
            printf(" - backward\n");
            printf(" - left\n");
            printf(" - right\n");
            printf(" - status\n");
            printf(" - help\n");
            printf(" - exit\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Drone Simulator. Farewell!\n");
            break;
        } else {
            printf("Unknown command! Type 'help' for a list of commands.\n");
        }

        sleep(1); // Simulate a short delay for realism
    }

    return 0;
}