//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)(void);
} command_t;

void fly_forward(void) {
    printf("Drone flying forward\n");
}

void turn_left(void) {
    printf("Drone turning left\n");
}

void turn_right(void) {
    printf("Drone turning right\n");
}

void land(void) {
    printf("Drone landing\n");
}

command_t commands[] = {
    {"fly_forward", fly_forward},
    {"turn_left", turn_left},
    {"turn_right", turn_right},
    {"land", land}
};

int num_commands = sizeof(commands) / sizeof(commands[0]);

void execute_command(char* input_command) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(input_command, commands[i].command) == 0) {
            commands[i].function();
            return;
        }
    }
    printf("Invalid command\n");
}

int main() {
    char input_command[MAX_COMMAND_LENGTH];

    printf("Welcome to the Drone Remote Control!\n");
    printf("Available commands: fly_forward, turn_left, turn_right, land\n");

    while (1) {
        printf("Enter command: ");
        fgets(input_command, MAX_COMMAND_LENGTH, stdin);
        input_command[strcspn(input_command, "\n")] = '\0'; // remove newline character
        execute_command(input_command);
    }

    return 0;
}