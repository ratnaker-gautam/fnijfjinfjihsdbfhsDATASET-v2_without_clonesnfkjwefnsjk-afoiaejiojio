//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void fly(void) {
    printf("The drone is flying.\n");
}

void land(void) {
    printf("The drone is landing.\n");
}

void takeoff(void) {
    printf("The drone is taking off.\n");
}

void left(void) {
    printf("The drone is turning left.\n");
}

void right(void) {
    printf("The drone is turning right.\n");
}

void forward(void) {
    printf("The drone is moving forward.\n");
}

void backward(void) {
    printf("The drone is moving backward.\n");
}

void up(void) {
    printf("The drone is moving up.\n");
}

void down(void) {
    printf("The drone is moving down.\n");
}

command_t commands[] = {
    {"fly", fly},
    {"land", land},
    {"takeoff", takeoff},
    {"left", left},
    {"right", right},
    {"forward", forward},
    {"backward", backward},
    {"up", up},
    {"down", down}
};

int num_commands = sizeof(commands) / sizeof(command_t);

void execute_command(char *command) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            (*commands[i].function)();
            return;
        }
    }
    printf("Invalid command.\n");
}

int main(int argc, char *argv[]) {
    char input[MAX_COMMAND_LENGTH];

    printf("Welcome to the Drone Remote Control!\n");
    printf("Enter commands to control the drone.\n");
    printf("Type 'help' for a list of available commands.\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        input[strcspn(input, "\n")] = '\0'; // remove newline character

        if (strcmp(input, "help") == 0) {
            printf("Available commands:\n");
            for (int i = 0; i < num_commands; i++) {
                printf("%s\n", commands[i].command);
            }
        } else {
            execute_command(input);
        }
    }

    return 0;
}