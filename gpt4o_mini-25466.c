//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    float x;
    float y;
    float z;
} Position;

typedef struct {
    float speed;
    Position position;
} Drone;

void initialize_drone(Drone *drone) {
    drone->speed = 0.0;
    drone->position.x = 0.0;
    drone->position.y = 0.0;
    drone->position.z = 0.0;
    printf("Drone initialized.\n");
}

void take_off(Drone *drone) {
    drone->position.z += 1.0;
    drone->speed = 1.0;
    printf("Drone taking off. Current altitude: %.2f meters.\n", drone->position.z);
}

void land(Drone *drone) {
    if (drone->position.z > 0) {
        drone->position.z = 0;
        drone->speed = 0.0;
        printf("Drone landed.\n");
    } else {
        printf("Drone is already on the ground.\n");
    }
}

void move_forward(Drone *drone) {
    drone->position.y += 1.0;
    printf("Drone moving forward. Position: (%.2f, %.2f, %.2f)\n", drone->position.x, drone->position.y, drone->position.z);
}

void move_backward(Drone *drone) {
    drone->position.y -= 1.0;
    printf("Drone moving backward. Position: (%.2f, %.2f, %.2f)\n", drone->position.x, drone->position.y, drone->position.z);
}

void move_left(Drone *drone) {
    drone->position.x -= 1.0;
    printf("Drone moving left. Position: (%.2f, %.2f, %.2f)\n", drone->position.x, drone->position.y, drone->position.z);
}

void move_right(Drone *drone) {
    drone->position.x += 1.0;
    printf("Drone moving right. Position: (%.2f, %.2f, %.2f)\n", drone->position.x, drone->position.y, drone->position.z);
}

void change_speed(Drone *drone, float new_speed) {
    drone->speed = new_speed;
    printf("Drone speed set to %.2f m/s.\n", drone->speed);
}

void show_status(Drone *drone) {
    printf("Drone Status - Position: (%.2f, %.2f, %.2f), Speed: %.2f m/s\n", drone->position.x, drone->position.y, drone->position.z, drone->speed);
}

int main() {
    Drone my_drone;
    char command[MAX_COMMAND_LENGTH];

    initialize_drone(&my_drone);

    printf("Welcome to the Drone Remote Control Interface!\n");
    printf("Available commands:\n");
    printf("  takeoff\n  land\n  forward\n  backward\n  left\n  right\n  speed <value>\n  status\n  exit\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "takeoff") == 0) {
            take_off(&my_drone);
        } else if (strcmp(command, "land") == 0) {
            land(&my_drone);
        } else if (strcmp(command, "forward") == 0) {
            move_forward(&my_drone);
        } else if (strcmp(command, "backward") == 0) {
            move_backward(&my_drone);
        } else if (strcmp(command, "left") == 0) {
            move_left(&my_drone);
        } else if (strcmp(command, "right") == 0) {
            move_right(&my_drone);
        } else if (strncmp(command, "speed ", 6) == 0) {
            float new_speed = atof(command + 6);
            change_speed(&my_drone, new_speed);
        } else if (strcmp(command, "status") == 0) {
            show_status(&my_drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the application. Goodbye!\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}