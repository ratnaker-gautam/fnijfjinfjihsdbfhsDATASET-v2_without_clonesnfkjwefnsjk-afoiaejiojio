//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256

typedef struct {
    char *status;
    int altitude;
    int x;
    int y;
} Drone;

void initialize_drone(Drone *drone) {
    drone->status = "grounded";
    drone->altitude = 0;
    drone->x = 0;
    drone->y = 0;
}

void take_off(Drone *drone) {
    if (drone->altitude == 0) {
        drone->altitude = 100; // Fly 100 meters high
        drone->status = "flying";
        printf("Drone has taken off\n");
    } else {
        printf("Drone is already in the air\n");
    }
}

void land(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude = 0;
        drone->status = "grounded";
        printf("Drone has landed\n");
    } else {
        printf("Drone is already on the ground\n");
    }
}

void move_forward(Drone *drone) {
    if (drone->altitude > 0) {
        drone->y += 1;
        printf("Drone moved forward to position (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("Drone must be airborne to move\n");
    }
}

void move_backward(Drone *drone) {
    if (drone->altitude > 0) {
        drone->y -= 1;
        printf("Drone moved backward to position (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("Drone must be airborne to move\n");
    }
}

void move_left(Drone *drone) {
    if (drone->altitude > 0) {
        drone->x -= 1;
        printf("Drone moved left to position (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("Drone must be airborne to move\n");
    }
}

void move_right(Drone *drone) {
    if (drone->altitude > 0) {
        drone->x += 1;
        printf("Drone moved right to position (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("Drone must be airborne to move\n");
    }
}

void display_status(Drone *drone) {
    printf("Drone Status: %s\n", drone->status);
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Current Position: (%d, %d)\n", drone->x, drone->y);
}

int main() {
    Drone drone;
    initialize_drone(&drone);

    char command[BUFFER_SIZE];

    printf("** Drone Remote Control Interface **\n");
    printf("Commands:\n");
    printf("1. takeoff\n");
    printf("2. land\n");
    printf("3. forward\n");
    printf("4. backward\n");
    printf("5. left\n");
    printf("6. right\n");
    printf("7. status\n");
    printf("8. exit\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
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
            display_status(&drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the drone control program...\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}