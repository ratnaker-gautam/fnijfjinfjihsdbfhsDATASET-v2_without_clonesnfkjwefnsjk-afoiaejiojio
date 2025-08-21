//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 20
#define MAX_COMMANDS 10

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void fly(void) {
    printf("Flying the drone...\n");
}

void land(void) {
    printf("Landing the drone...\n");
}

void takeoff(void) {
    printf("Taking off the drone...\n");
}

void rotate_left(void) {
    printf("Rotating the drone left...\n");
}

void rotate_right(void) {
    printf("Rotating the drone right...\n");
}

void move_forward(void) {
    printf("Moving the drone forward...\n");
}

void move_backward(void) {
    printf("Moving the drone backward...\n");
}

void move_up(void) {
    printf("Moving the drone up...\n");
}

void move_down(void) {
    printf("Moving the drone down...\n");
}

int main() {
    command_t commands[MAX_COMMANDS] = {
        {"fly", fly},
        {"land", land},
        {"takeoff", takeoff},
        {"rotate_left", rotate_left},
        {"rotate_right", rotate_right},
        {"move_forward", move_forward},
        {"move_backward", move_backward},
        {"move_up", move_up},
        {"move_down", move_down}
    };

    char input[MAX_COMMAND_LENGTH];
    int num_commands = 0;

    printf("Enter commands (type 'done' when finished):\n");
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        if (num_commands >= MAX_COMMANDS) {
            printf("Maximum number of commands reached.\n");
            break;
        }

        input[strcspn(input, "\n")] = '\0';
        commands[num_commands].command = strdup(input);
        num_commands++;
    }

    printf("\nCommands entered:\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%s\n", commands[i].command);
    }

    printf("\nExecuting commands:\n");
    for (int i = 0; i < num_commands; i++) {
        (*commands[i].function)();
    }

    for (int i = 0; i < num_commands; i++) {
        free(commands[i].command);
    }

    return 0;
}