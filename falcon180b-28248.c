//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_NUM_COMMANDS 10

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)();
} command_t;

command_t commands[MAX_NUM_COMMANDS];
int num_commands = 0;

void register_command(char* command, void (*function)()) {
    if (num_commands >= MAX_NUM_COMMANDS) {
        printf("Error: Too many commands registered.\n");
        return;
    }

    strcpy(commands[num_commands].command, command);
    commands[num_commands].function = function;

    num_commands++;
}

void execute_command(char* input) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(input, commands[i].command) == 0) {
            (*commands[i].function)();
            return;
        }
    }

    printf("Invalid command.\n");
}

void move_forward() {
    printf("Drone moving forward...\n");
}

void move_backward() {
    printf("Drone moving backward...\n");
}

void move_left() {
    printf("Drone moving left...\n");
}

void move_right() {
    printf("Drone moving right...\n");
}

void rotate_left() {
    printf("Drone rotating left...\n");
}

void rotate_right() {
    printf("Drone rotating right...\n");
}

void takeoff() {
    printf("Drone taking off...\n");
}

void land() {
    printf("Drone landing...\n");
}

int main() {
    register_command("forward", move_forward);
    register_command("backward", move_backward);
    register_command("left", move_left);
    register_command("right", move_right);
    register_command("rotate_left", rotate_left);
    register_command("rotate_right", rotate_right);
    register_command("takeoff", takeoff);
    register_command("land", land);

    char input[MAX_COMMAND_LENGTH];

    while (true) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        input[strcspn(input, "\n")] = '\0';

        execute_command(input);
    }

    return 0;
}