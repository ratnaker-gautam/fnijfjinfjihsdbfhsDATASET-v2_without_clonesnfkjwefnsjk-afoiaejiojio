//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define GRID_SIZE 10
#define MAX_COMMAND_LENGTH 20

typedef enum {
    FORWARD,
    REVERSE,
    TURN_LEFT,
    TURN_RIGHT,
    STOP,
    INVALID
} Command;

typedef struct {
    int x;
    int y;
    char direction; // N, S, E, W
} Vehicle;

void initialize_vehicle(Vehicle* v) {
    v->x = GRID_SIZE / 2;
    v->y = GRID_SIZE / 2;
    v->direction = 'N';
}

void print_grid(Vehicle* v) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == v->y && j == v->x) {
                printf(" V "); // Vehicle position
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

Command get_command() {
    char command[MAX_COMMAND_LENGTH];
    printf("Enter command (w/a/s/d for move, q to quit): ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);
    command[strcspn(command, "\n")] = 0; // Remove newline character

    if (strcmp(command, "w") == 0) return FORWARD;
    if (strcmp(command, "s") == 0) return REVERSE;
    if (strcmp(command, "a") == 0) return TURN_LEFT;
    if (strcmp(command, "d") == 0) return TURN_RIGHT;
    if (strcmp(command, "q") == 0) return STOP; // Use STOP as quit command

    return INVALID;
}

void move_vehicle(Vehicle* v, Command cmd) {
    switch (cmd) {
        case FORWARD:
            if (v->direction == 'N' && v->y > 0) v->y--;
            if (v->direction == 'S' && v->y < GRID_SIZE - 1) v->y++;
            if (v->direction == 'E' && v->x < GRID_SIZE - 1) v->x++;
            if (v->direction == 'W' && v->x > 0) v->x--;
            break;
        case REVERSE:
            if (v->direction == 'N' && v->y < GRID_SIZE - 1) v->y++;
            if (v->direction == 'S' && v->y > 0) v->y--;
            if (v->direction == 'E' && v->x > 0) v->x--;
            if (v->direction == 'W' && v->x < GRID_SIZE - 1) v->x++;
            break;
        case TURN_LEFT:
            if (v->direction == 'N') v->direction = 'W';
            else if (v->direction == 'W') v->direction = 'S';
            else if (v->direction == 'S') v->direction = 'E';
            else if (v->direction == 'E') v->direction = 'N';
            break;
        case TURN_RIGHT:
            if (v->direction == 'N') v->direction = 'E';
            else if (v->direction == 'E') v->direction = 'S';
            else if (v->direction == 'S') v->direction = 'W';
            else if (v->direction == 'W') v->direction = 'N';
            break;
        case STOP:
        case INVALID:
            printf("Invalid command. Please use valid controls.\n");
            break;
    }
}

int main() {
    Vehicle vehicle;
    initialize_vehicle(&vehicle);
    printf("Remote Control Vehicle Simulation\n");
    printf("Controls: 'w' - Forward, 's' - Backward, 'a' - Turn Left, 'd' - Turn Right, 'q' - Quit\n");

    Command command;
    while (1) {
        print_grid(&vehicle);
        command = get_command();
        if (command == STOP) {
            printf("Exiting simulation. Goodbye!\n");
            break;
        }
        move_vehicle(&vehicle, command);
    }

    return 0;
}