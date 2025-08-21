//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    int x;
    int y;
    char direction; // N, S, E, W
} Vehicle;

void init_vehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
    v->direction = 'N'; // Start facing North
}

void display_status(Vehicle *v) {
    printf("Vehicle Position: (%d, %d) Direction: %c\n", v->x, v->y, v->direction);
}

void move_forward(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->y++; break;
        case 'S': v->y--; break;
        case 'E': v->x++; break;
        case 'W': v->x--; break;
    }
}

void move_backward(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->y--; break;
        case 'S': v->y++; break;
        case 'E': v->x--; break;
        case 'W': v->x++; break;
    }
}

void turn_left(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->direction = 'W'; break;
        case 'S': v->direction = 'E'; break;
        case 'E': v->direction = 'N'; break;
        case 'W': v->direction = 'S'; break;
    }
}

void turn_right(Vehicle *v) {
    switch (v->direction) {
        case 'N': v->direction = 'E'; break;
        case 'S': v->direction = 'W'; break;
        case 'E': v->direction = 'S'; break;
        case 'W': v->direction = 'N'; break;
    }
}

void process_command(const char *command, Vehicle *v) {
    if (strcmp(command, "forward") == 0) {
        move_forward(v);
    } else if (strcmp(command, "backward") == 0) {
        move_backward(v);
    } else if (strcmp(command, "left") == 0) {
        turn_left(v);
    } else if (strcmp(command, "right") == 0) {
        turn_right(v);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    Vehicle myVehicle;
    char command[MAX_COMMAND_LENGTH];

    init_vehicle(&myVehicle);

    printf("RC Vehicle Simulation\n");
    printf("Commands: forward, backward, left, right, exit\n");
    
    while (1) {
        display_status(&myVehicle);
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation...\n");
            break;
        }

        process_command(command, &myVehicle);
    }

    return 0;
}