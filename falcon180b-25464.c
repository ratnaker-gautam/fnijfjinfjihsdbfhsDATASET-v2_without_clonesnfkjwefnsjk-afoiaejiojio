//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 80
#define NUM_COMMANDS 10

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void move_forward(void) {
    printf("Drone moves forward.\n");
}

void turn_left(void) {
    printf("Drone turns left.\n");
}

void turn_right(void) {
    printf("Drone turns right.\n");
}

void hover(void) {
    printf("Drone hovers in place.\n");
}

void takeoff(void) {
    printf("Drone takes off.\n");
}

void land(void) {
    printf("Drone lands.\n");
}

void emergency_stop(void) {
    printf("Drone stops immediately.\n");
}

command_t commands[NUM_COMMANDS] = {
    {"move_forward", move_forward},
    {"turn_left", turn_left},
    {"turn_right", turn_right},
    {"hover", hover},
    {"takeoff", takeoff},
    {"land", land},
    {"emergency_stop", emergency_stop},
    {"", NULL}
};

int main(int argc, char *argv[]) {
    printf("Welcome to the Drone Remote Control.\n");
    printf("Type 'help' for a list of commands.\n");

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        char *command = strtok(input, " ");
        if (command == NULL)
            continue;

        command_t *c = commands;
        while (c->command!= NULL) {
            if (strcmp(c->command, command) == 0) {
                c->function();
                break;
            }
            c++;
        }

        if (c->command == NULL) {
            printf("Invalid command.\n");
        }
    }

    return 0;
}