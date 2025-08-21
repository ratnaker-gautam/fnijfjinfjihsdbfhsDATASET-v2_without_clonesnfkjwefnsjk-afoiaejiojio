//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 10

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)();
} command_t;

void move_forward(void) {
    printf("Moving forward...\n");
}

void move_backward(void) {
    printf("Moving backward...\n");
}

void turn_left(void) {
    printf("Turning left...\n");
}

void turn_right(void) {
    printf("Turning right...\n");
}

void stop(void) {
    printf("Stopping...\n");
}

int main(int argc, char *argv[]) {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;
    char input[MAX_COMMAND_LENGTH];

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

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }
    }

    return 0;
}