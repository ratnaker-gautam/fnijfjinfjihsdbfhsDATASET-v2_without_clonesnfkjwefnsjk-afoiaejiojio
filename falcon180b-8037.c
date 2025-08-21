//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10

struct command {
    char *name;
    void (*func)(void);
};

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

void stop(void) {
    printf("Vehicle is stopping\n");
}

int main(int argc, char *argv[]) {
    struct command commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands++] = (struct command) {
       .name = "move_forward",
       .func = move_forward
    };

    commands[num_commands++] = (struct command) {
       .name = "move_backward",
       .func = move_backward
    };

    commands[num_commands++] = (struct command) {
       .name = "turn_left",
       .func = turn_left
    };

    commands[num_commands++] = (struct command) {
       .name = "turn_right",
       .func = turn_right
    };

    commands[num_commands++] = (struct command) {
       .name = "stop",
       .func = stop
    };

    char input[64];
    while (1) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);
        char *token = strtok(input, " ");
        if (token == NULL)
            continue;

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(token, commands[i].name) == 0) {
                commands[i].func();
                break;
            }
        }
    }

    return 0;
}