//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define NUM_COMMANDS 4

typedef struct {
    char *command;
    void (*function)();
} command_t;

void takeoff() {
    printf("Taking off...\n");
}

void land() {
    printf("Landing...\n");
}

void forward() {
    printf("Moving forward...\n");
}

void backward() {
    printf("Moving backward...\n");
}

command_t commands[NUM_COMMANDS] = {
    {"takeoff", takeoff},
    {"land", land},
    {"forward", forward},
    {"backward", backward}
};

int main() {
    char input[MAX_COMMAND_LENGTH];
    printf("Enter a command: ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    input[strcspn(input, "\n")] = '\0'; // remove newline character from input

    char *command = tolower(input);

    for (int i = 0; i < NUM_COMMANDS; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            commands[i].function();
        }
    }

    return 0;
}