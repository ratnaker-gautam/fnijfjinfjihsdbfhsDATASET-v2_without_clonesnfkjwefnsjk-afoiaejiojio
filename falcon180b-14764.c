//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20
#define NUM_COMMANDS 4

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)();
} command_t;

void move_forward(void) {
    printf("Vehicle is moving forward\n");
}

void move_backward(void) {
    printf("Vehicle is moving backward\n");
}

void turn_left(void) {
    printf("Vehicle is turning left\n");
}

void turn_right(void) {
    printf("Vehicle is turning right\n");
}

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    command_t commands[NUM_COMMANDS];

    strcpy(commands[0].command, "move_forward");
    commands[0].function = move_forward;

    strcpy(commands[1].command, "move_backward");
    commands[1].function = move_backward;

    strcpy(commands[2].command, "turn_left");
    commands[2].function = turn_left;

    strcpy(commands[3].command, "turn_right");
    commands[3].function = turn_right;

    while (1) {
        printf("Enter command: ");
        scanf("%s", input);

        for (int i = 0; i < NUM_COMMANDS; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                (*(commands[i].function))();
            }
        }

        if (strcmp(input, "exit") == 0) {
            break;
        }
    }

    return 0;
}