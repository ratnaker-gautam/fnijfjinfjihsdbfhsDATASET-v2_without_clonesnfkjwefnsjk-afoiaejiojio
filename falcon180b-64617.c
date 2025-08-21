//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

struct command {
    char name[MAX_COMMAND_LENGTH];
    void (*handler)(void);
};

void move_forward(void) {
    printf("Moving forward\n");
}

void move_backward(void) {
    printf("Moving backward\n");
}

void turn_left(void) {
    printf("Turning left\n");
}

void turn_right(void) {
    printf("Turning right\n");
}

void stop(void) {
    printf("Stopping\n");
}

int main() {
    struct command commands[MAX_COMMANDS] = {
        {"forward", move_forward},
        {"backward", move_backward},
        {"left", turn_left},
        {"right", turn_right},
        {"stop", stop},
        {"", NULL}
    };

    char input[MAX_COMMAND_LENGTH];

    printf("Enter commands (type'stop' to exit):\n");

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "stop") == 0) {
            break;
        }

        for (int i = 0; commands[i].name[0]!= '\0'; i++) {
            if (strcmp(commands[i].name, input) == 0) {
                commands[i].handler();
                break;
            }
        }
    }

    return 0;
}