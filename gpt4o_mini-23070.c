//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 50

typedef enum {
    DRONE_IDLE,
    DRONE_FLYING
} DroneState;

typedef struct {
    float altitude; // current altitude
    float latitude; // current latitude
    float longitude; // current longitude
    DroneState state; // current state of the drone
} Drone;

void initialize_drone(Drone *drone) {
    drone->altitude = 0.0;
    drone->latitude = 0.0;
    drone->longitude = 0.0;
    drone->state = DRONE_IDLE;

    printf("Drone initialized. State: IDLE\n");
}

void take_off(Drone *drone) {
    if (drone->state == DRONE_IDLE) {
        drone->state = DRONE_FLYING;
        drone->altitude += 10.0; // ascends by 10 meters
        printf("Drone taking off. Current altitude: %.2f meters\n", drone->altitude);
    } else {
        printf("Drone is already flying. Altitude: %.2f meters\n", drone->altitude);
    }
}

void land(Drone *drone) {
    if (drone->state == DRONE_FLYING) {
        drone->state = DRONE_IDLE;
        drone->altitude = 0.0; // lands
        printf("Drone landing. Current altitude: %.2f meters\n", drone->altitude);
    } else {
        printf("Drone is already on the ground.\n");
    }
}

void move_forward(Drone *drone) {
    if (drone->state == DRONE_FLYING) {
        drone->latitude += 0.01; // moves forward by 0.01 degrees
        printf("Drone moving forward. Current location: (%.2f, %.2f)\n", drone->latitude, drone->longitude);
    } else {
        printf("Cannot move. Drone is not flying.\n");
    }
}

void move_backward(Drone *drone) {
    if (drone->state == DRONE_FLYING) {
        drone->latitude -= 0.01; // moves backward by 0.01 degrees
        printf("Drone moving backward. Current location: (%.2f, %.2f)\n", drone->latitude, drone->longitude);
    } else {
        printf("Cannot move. Drone is not flying.\n");
    }
}

void move_left(Drone *drone) {
    if (drone->state == DRONE_FLYING) {
        drone->longitude -= 0.01; // moves left by 0.01 degrees
        printf("Drone moving left. Current location: (%.2f, %.2f)\n", drone->latitude, drone->longitude);
    } else {
        printf("Cannot move. Drone is not flying.\n");
    }
}

void move_right(Drone *drone) {
    if (drone->state == DRONE_FLYING) {
        drone->longitude += 0.01; // moves right by 0.01 degrees
        printf("Drone moving right. Current location: (%.2f, %.2f)\n", drone->latitude, drone->longitude);
    } else {
        printf("Cannot move. Drone is not flying.\n");
    }
}

void show_status(Drone *drone) {
    printf("Drone Status:\n");
    printf("State: %s\n", drone->state == DRONE_IDLE ? "IDLE" : "FLYING");
    printf("Current Altitude: %.2f meters\n", drone->altitude);
    printf("Current Location: (%.2f, %.2f)\n", drone->latitude, drone->longitude);
}

int main() {
    Drone drone;
    char command[MAX_COMMAND_LENGTH];

    initialize_drone(&drone);

    printf("Available Commands:\n");
    printf("take_off, land, forward, backward, left, right, status, exit\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "take_off") == 0) {
            take_off(&drone);
        } else if (strcmp(command, "land") == 0) {
            land(&drone);
        } else if (strcmp(command, "forward") == 0) {
            move_forward(&drone);
        } else if (strcmp(command, "backward") == 0) {
            move_backward(&drone);
        } else if (strcmp(command, "left") == 0) {
            move_left(&drone);
        } else if (strcmp(command, "right") == 0) {
            move_right(&drone);
        } else if (strcmp(command, "status") == 0) {
            show_status(&drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the drone control program.\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}