//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10

typedef struct {
    char *command;
    void (*handler)(void);
} command_t;

void takeoff(void) {
    printf("Taking off...\n");
}

void land(void) {
    printf("Landing...\n");
}

void move_forward(void) {
    printf("Moving forward...\n");
}

void move_backward(void) {
    printf("Moving backward...\n");
}

void move_left(void) {
    printf("Moving left...\n");
}

void move_right(void) {
    printf("Moving right...\n");
}

void rotate_left(void) {
    printf("Rotating left...\n");
}

void rotate_right(void) {
    printf("Rotating right...\n");
}

int main(int argc, char *argv[]) {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    // Register commands
    commands[num_commands++] = (command_t){ "takeoff", takeoff };
    commands[num_commands++] = (command_t){ "land", land };
    commands[num_commands++] = (command_t){ "forward", move_forward };
    commands[num_commands++] = (command_t){ "backward", move_backward };
    commands[num_commands++] = (command_t){ "left", move_left };
    commands[num_commands++] = (command_t){ "right", move_right };
    commands[num_commands++] = (command_t){ "rotate_left", rotate_left };
    commands[num_commands++] = (command_t){ "rotate_right", rotate_right };

    // Read input and execute commands
    char input[100];
    while (fgets(input, 100, stdin)!= NULL) {
        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].handler();
                break;
            }
        }
    }

    return 0;
}