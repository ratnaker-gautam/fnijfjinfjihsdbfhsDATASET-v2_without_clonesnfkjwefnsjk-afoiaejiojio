//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void takeoff(void) {
    printf("Taking off!\n");
}

void land(void) {
    printf("Landing!\n");
}

void move_forward(void) {
    printf("Moving forward!\n");
}

void move_backward(void) {
    printf("Moving backward!\n");
}

void move_left(void) {
    printf("Moving left!\n");
}

void move_right(void) {
    printf("Moving right!\n");
}

void rotate_left(void) {
    printf("Rotating left!\n");
}

void rotate_right(void) {
    printf("Rotating right!\n");
}

int main(void) {
    command_t commands[MAX_COMMANDS] = {
        {"takeoff", takeoff},
        {"land", land},
        {"forward", move_forward},
        {"backward", move_backward},
        {"left", move_left},
        {"right", move_right},
        {"rotate_left", rotate_left},
        {"rotate_right", rotate_right}
    };

    int num_commands = sizeof(commands) / sizeof(command_t);

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }
    }

    return 0;
}