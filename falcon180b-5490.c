//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void move_forward(void) {
    printf("Drone is moving forward.\n");
}

void move_backward(void) {
    printf("Drone is moving backward.\n");
}

void move_left(void) {
    printf("Drone is moving left.\n");
}

void move_right(void) {
    printf("Drone is moving right.\n");
}

void take_off(void) {
    printf("Drone is taking off.\n");
}

void land(void) {
    printf("Drone is landing.\n");
}

void emergency_stop(void) {
    printf("Drone emergency stop.\n");
}

command_t commands[] = {
    {"forward", move_forward},
    {"backward", move_backward},
    {"left", move_left},
    {"right", move_right},
    {"takeoff", take_off},
    {"land", land},
    {"stop", emergency_stop}
};

int num_commands = sizeof(commands) / sizeof(command_t);

void execute_command(char *input) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(input, commands[i].command) == 0) {
            (*commands[i].function)();
            return;
        }
    }
    printf("Invalid command.\n");
}

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];

    printf("Drone Remote Control\n");
    printf("Enter commands:\n");

    while (1) {
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        execute_command(input);
    }

    return 0;
}