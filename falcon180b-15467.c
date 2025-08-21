//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)(void);
} command_t;

void forward(void) {
    printf("Vehicle moving forward\n");
}

void backward(void) {
    printf("Vehicle moving backward\n");
}

void left(void) {
    printf("Vehicle turning left\n");
}

void right(void) {
    printf("Vehicle turning right\n");
}

void stop(void) {
    printf("Vehicle stopped\n");
}

int main(int argc, char **argv) {
    int i;
    char input[MAX_COMMAND_LENGTH];
    command_t commands[MAX_COMMANDS] = {{"forward", forward},
                                        {"backward", backward},
                                        {"left", left},
                                        {"right", right},
                                        {"stop", stop}};

    printf("Remote control vehicle simulator\n");
    printf("Enter commands:\n");

    for (i = 0; i < MAX_COMMANDS; i++) {
        printf("%s\n", commands[i].command);
    }

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (i = 0; i < MAX_COMMANDS; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                (*(commands[i].function))();
                break;
            }
        }

        if (i == MAX_COMMANDS) {
            printf("Invalid command\n");
        }
    }

    return 0;
}