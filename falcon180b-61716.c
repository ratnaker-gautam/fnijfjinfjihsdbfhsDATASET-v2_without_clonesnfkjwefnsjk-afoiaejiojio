//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_NUM_COMMANDS 10

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int (*func)(void);
} command_t;

void fly_forward(void) {
    printf("Drone flying forward.\n");
}

void fly_backward(void) {
    printf("Drone flying backward.\n");
}

void fly_left(void) {
    printf("Drone flying left.\n");
}

void fly_right(void) {
    printf("Drone flying right.\n");
}

void takeoff(void) {
    printf("Drone taking off.\n");
}

void land(void) {
    printf("Drone landing.\n");
}

void initialize_commands(command_t commands[MAX_NUM_COMMANDS]) {
    strcpy(commands[0].command, "fly_forward");
    commands[0].func = &fly_forward;

    strcpy(commands[1].command, "fly_backward");
    commands[1].func = &fly_backward;

    strcpy(commands[2].command, "fly_left");
    commands[2].func = &fly_left;

    strcpy(commands[3].command, "fly_right");
    commands[3].func = &fly_right;

    strcpy(commands[4].command, "takeoff");
    commands[4].func = &takeoff;

    strcpy(commands[5].command, "land");
    commands[5].func = &land;
}

void process_command(command_t commands[MAX_NUM_COMMANDS], char* input) {
    int i;
    for (i = 0; i < MAX_NUM_COMMANDS; i++) {
        if (strcmp(commands[i].command, input) == 0) {
            (*commands[i].func)();
            return;
        }
    }
    printf("Invalid command.\n");
}

int main(int argc, char* argv[]) {
    command_t commands[MAX_NUM_COMMANDS];
    initialize_commands(commands);

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        scanf("%s", input);
        process_command(commands, input);
    }

    return 0;
}