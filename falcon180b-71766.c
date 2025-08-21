//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)();
} command_t;

void move_forward() {
    printf("Vehicle moving forward\n");
}

void move_backward() {
    printf("Vehicle moving backward\n");
}

void turn_left() {
    printf("Vehicle turning left\n");
}

void turn_right() {
    printf("Vehicle turning right\n");
}

void stop() {
    printf("Vehicle stopped\n");
}

int main() {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    // Add commands
    strcpy(commands[num_commands].command, "move_forward");
    commands[num_commands].function = move_forward;
    num_commands++;

    strcpy(commands[num_commands].command, "move_backward");
    commands[num_commands].function = move_backward;
    num_commands++;

    strcpy(commands[num_commands].command, "turn_left");
    commands[num_commands].function = turn_left;
    num_commands++;

    strcpy(commands[num_commands].command, "turn_right");
    commands[num_commands].function = turn_right;
    num_commands++;

    strcpy(commands[num_commands].command, "stop");
    commands[num_commands].function = stop;
    num_commands++;

    // Read commands from user
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        scanf("%s", input);

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].function();
            }
        }

        if (strcmp(input, "exit") == 0) {
            break;
        }
    }

    return 0;
}