//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)(void);
} command_t;

void fly(void) {
    printf("Drone is flying\n");
}

void land(void) {
    printf("Drone is landing\n");
}

void takeoff(void) {
    printf("Drone is taking off\n");
}

void move_forward(void) {
    printf("Drone is moving forward\n");
}

void move_backward(void) {
    printf("Drone is moving backward\n");
}

void move_left(void) {
    printf("Drone is moving left\n");
}

void move_right(void) {
    printf("Drone is moving right\n");
}

void rotate_left(void) {
    printf("Drone is rotating left\n");
}

void rotate_right(void) {
    printf("Drone is rotating right\n");
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    command_t commands[MAX_COMMANDS] = {{"fly", fly}, {"land", land}, {"takeoff", takeoff}, {"forward", move_forward}, {"backward", move_backward}, {"left", move_left}, {"right", move_right}, {"rotate_left", rotate_left}, {"rotate_right", rotate_right}};
    int num_commands = 0;

    printf("Enter commands (type 'done' when finished):\n");
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                printf("Duplicate command: %s\n", input);
                break;
            }
        }

        if (num_commands >= MAX_COMMANDS) {
            printf("Maximum number of commands reached\n");
            break;
        }

        strcpy(commands[num_commands].command, input);
        num_commands++;
    }

    printf("\nCommands:\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%s\n", commands[i].command);
    }

    return 0;
}