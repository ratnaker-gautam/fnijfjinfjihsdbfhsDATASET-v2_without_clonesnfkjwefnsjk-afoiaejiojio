//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define INITIAL_X 0
#define INITIAL_Y 0

typedef struct {
    int x;
    int y;
} Position;

void display_commands() {
    printf("Available commands:\n");
    printf("1. move forward   : 'forward'\n");
    printf("2. move backward  : 'backward'\n");
    printf("3. turn left     : 'left'\n");
    printf("4. turn right    : 'right'\n");
    printf("5. stop          : 'stop'\n");
    printf("6. exit          : 'exit'\n");
}

void move_forward(Position *pos) {
    pos->y += 1; 
    printf("Robot moved forward to (%d, %d)\n", pos->x, pos->y);
}

void move_backward(Position *pos) {
    pos->y -= 1; 
    printf("Robot moved backward to (%d, %d)\n", pos->x, pos->y);
}

void turn_left(Position *pos) {
    pos->x -= 1; 
    printf("Robot turned left to (%d, %d)\n", pos->x, pos->y);
}

void turn_right(Position *pos) {
    pos->x += 1; 
    printf("Robot turned right to (%d, %d)\n", pos->x, pos->y);
}

void stop(Position *pos) {
    printf("Robot stopped at (%d, %d)\n", pos->x, pos->y);
}

void execute_command(Position *pos, const char *command) {
    if (strcmp(command, "forward") == 0) {
        move_forward(pos);
    } else if (strcmp(command, "backward") == 0) {
        move_backward(pos);
    } else if (strcmp(command, "left") == 0) {
        turn_left(pos);
    } else if (strcmp(command, "right") == 0) {
        turn_right(pos);
    } else if (strcmp(command, "stop") == 0) {
        stop(pos);
    } else if (strcmp(command, "exit") == 0) {
        printf("Exiting program...\n");
        exit(0);
    } else {
        printf("Unknown command: '%s'\n", command);
        display_commands();
    }
}

int main() {
    Position robot_position = {INITIAL_X, INITIAL_Y};
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to Robot Movement Control System\n");
    display_commands();

    while (1) {
        printf("Enter command: ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("ERROR: Failed to read command.\n");
            continue;
        }

        command[strcspn(command, "\n")] = 0; // Remove trailing newline
        execute_command(&robot_position, command);
    }

    return 0;
}