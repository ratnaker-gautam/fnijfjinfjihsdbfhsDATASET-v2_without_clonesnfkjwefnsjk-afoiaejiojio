//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: recursive
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>

#define MAX_SIZE 100
#define MAX_STRING_LENGTH 20
#define MAX_NUM_OF_COMMANDS 20

typedef struct {
    char *command;
    int (*function)(void);
} command_t;

void move_forward(void);
void turn_left(void);
void turn_right(void);
void stop(void);

int main() {
    command_t commands[MAX_NUM_OF_COMMANDS];
    int num_of_commands = 0;
    char input[MAX_STRING_LENGTH];
    int i = 0;

    // Initialize command table
    commands[num_of_commands].command = "move_forward";
    commands[num_of_commands].function = move_forward;
    num_of_commands++;

    commands[num_of_commands].command = "turn_left";
    commands[num_of_commands].function = turn_left;
    num_of_commands++;

    commands[num_of_commands].command = "turn_right";
    commands[num_of_commands].function = turn_right;
    num_of_commands++;

    commands[num_of_commands].command = "stop";
    commands[num_of_commands].function = stop;
    num_of_commands++;

    // Main loop
    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_STRING_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        i = 0;
        while (i < num_of_commands) {
            if (strcmp(commands[i].command, input) == 0) {
                (*commands[i].function)();
                break;
            }
            i++;
        }

        if (i == num_of_commands) {
            printf("Invalid command\n");
        }
    }

    return 0;
}

void move_forward() {
    printf("Vehicle moving forward\n");
}

void turn_left() {
    printf("Vehicle turning left\n");
}

void turn_right() {
    printf("Vehicle turning right\n");
}

void stop() {
    printf("Vehicle stopped\n");
}