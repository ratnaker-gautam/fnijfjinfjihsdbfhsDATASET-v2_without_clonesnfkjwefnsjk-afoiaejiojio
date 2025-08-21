//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50

typedef enum { FORWARD, BACKWARD, LEFT, RIGHT, STOP, EXIT } Command;

typedef struct {
    int x;
    int y;
} Position;

void display_position(Position pos) {
    printf("Vehicle is at position (%d, %d)\n", pos.x, pos.y);
}

Command parse_command(const char *input) {
    if (strcmp(input, "forward") == 0) {
        return FORWARD;
    } else if (strcmp(input, "backward") == 0) {
        return BACKWARD;
    } else if (strcmp(input, "left") == 0) {
        return LEFT;
    } else if (strcmp(input, "right") == 0) {
        return RIGHT;
    } else if (strcmp(input, "stop") == 0) {
        return STOP;
    } else if (strcmp(input, "exit") == 0) {
        return EXIT;
    } else {
        fprintf(stderr, "Invalid command: %s\n", input);
        return -1; // invalid command
    }
}

void update_position(Position *pos, Command cmd) {
    switch (cmd) {
        case FORWARD:
            pos->y++;
            break;
        case BACKWARD:
            pos->y--;
            break;
        case LEFT:
            pos->x--;
            break;
        case RIGHT:
            pos->x++;
            break;
        case STOP:
            // Do nothing, vehicle is stopped
            break;
        default:
            break;
    }
}

int main() {
    Position vehicle_position = {0, 0};
    char command_input[MAX_COMMAND_LENGTH];

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Commands: forward, backward, left, right, stop, exit\n");

    while (1) {
        printf("Enter command: ");
        if (!fgets(command_input, sizeof(command_input), stdin)) {
            fprintf(stderr, "Error reading input.\n");
            continue;
        }

        // Remove newline character from the input
        size_t len = strlen(command_input);
        if (len > 0 && command_input[len - 1] == '\n') {
            command_input[len - 1] = '\0';
        }

        Command cmd = parse_command(command_input);
        
        if (cmd == -1) {
            continue; // Skip the loop if command is invalid
        } else if (cmd == EXIT) {
            printf("Exiting the simulation. Goodbye!\n");
            break;
        }

        update_position(&vehicle_position, cmd);
        display_position(vehicle_position);
    }

    return 0;
}