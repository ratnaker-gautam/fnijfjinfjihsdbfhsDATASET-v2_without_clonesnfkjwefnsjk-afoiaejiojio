//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SPEED 10

typedef struct {
    int x;
    int y;
    int speed;
    char direction[10];
} Vehicle;

void initialize_vehicle(Vehicle* v) {
    v->x = 0;
    v->y = 0;
    v->speed = 0;
    strcpy(v->direction, "STATIONARY");
}

void move_forward(Vehicle* v) {
    if (strcmp(v->direction, "NORTH") == 0) {
        v->y += v->speed;
    } else if (strcmp(v->direction, "SOUTH") == 0) {
        v->y -= v->speed;
    } else if (strcmp(v->direction, "EAST") == 0) {
        v->x += v->speed;
    } else if (strcmp(v->direction, "WEST") == 0) {
        v->x -= v->speed;
    }
}

void turn_left(Vehicle* v) {
    if (strcmp(v->direction, "NORTH") == 0) {
        strcpy(v->direction, "WEST");
    } else if (strcmp(v->direction, "WEST") == 0) {
        strcpy(v->direction, "SOUTH");
    } else if (strcmp(v->direction, "SOUTH") == 0) {
        strcpy(v->direction, "EAST");
    } else if (strcmp(v->direction, "EAST") == 0) {
        strcpy(v->direction, "NORTH");
    }
}

void turn_right(Vehicle* v) {
    if (strcmp(v->direction, "NORTH") == 0) {
        strcpy(v->direction, "EAST");
    } else if (strcmp(v->direction, "EAST") == 0) {
        strcpy(v->direction, "SOUTH");
    } else if (strcmp(v->direction, "SOUTH") == 0) {
        strcpy(v->direction, "WEST");
    } else if (strcmp(v->direction, "WEST") == 0) {
        strcpy(v->direction, "NORTH");
    }
}

void set_speed(Vehicle* v, int speed) {
    if (speed >= 0 && speed <= MAX_SPEED) {
        v->speed = speed;
    } else {
        printf("Speed must be between 0 and %d.\n", MAX_SPEED);
    }
}

void display_vehicle_status(Vehicle* v) {
    printf("Vehicle Status:\n");
    printf("Position: (%d, %d)\n", v->x, v->y);
    printf("Speed: %d\n", v->speed);
    printf("Direction: %s\n", v->direction);
}

int main() {
    Vehicle rc_vehicle;
    initialize_vehicle(&rc_vehicle);

    char command[256];
    int running = 1;

    while (running) {
        display_vehicle_status(&rc_vehicle);
        printf("Enter command (MOVE FORWARD, TURN LEFT, TURN RIGHT, SET SPEED <value>, EXIT):\n");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strncmp(command, "MOVE FORWARD", 12) == 0) {
            move_forward(&rc_vehicle);
        } else if (strncmp(command, "TURN LEFT", 9) == 0) {
            turn_left(&rc_vehicle);
        } else if (strncmp(command, "TURN RIGHT", 10) == 0) {
            turn_right(&rc_vehicle);
        } else if (strncmp(command, "SET SPEED", 9) == 0) {
            int speed;
            sscanf(command + 10, "%d", &speed);
            set_speed(&rc_vehicle, speed);
        } else if (strncmp(command, "EXIT", 4) == 0) {
            running = 0;
        } else {
            printf("Invalid command. Please try again.\n");
        }

        usleep(500000); // Simulate time passing
    }

    printf("Simulation ended. Final ");
    display_vehicle_status(&rc_vehicle);

    return 0;
}