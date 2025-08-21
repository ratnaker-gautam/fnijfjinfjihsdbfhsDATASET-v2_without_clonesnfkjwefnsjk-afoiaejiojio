//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void move_forward(void) {
    printf("Drone moving forward\n");
}

void move_backward(void) {
    printf("Drone moving backward\n");
}

void move_left(void) {
    printf("Drone moving left\n");
}

void move_right(void) {
    printf("Drone moving right\n");
}

void turn_left(void) {
    printf("Drone turning left\n");
}

void turn_right(void) {
    printf("Drone turning right\n");
}

void takeoff(void) {
    printf("Drone taking off\n");
}

void land(void) {
    printf("Drone landing\n");
}

int main(int argc, char *argv[]) {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    // Add commands
    commands[num_commands].command = "forward";
    commands[num_commands].function = move_forward;
    num_commands++;

    commands[num_commands].command = "backward";
    commands[num_commands].function = move_backward;
    num_commands++;

    commands[num_commands].command = "left";
    commands[num_commands].function = move_left;
    num_commands++;

    commands[num_commands].command = "right";
    commands[num_commands].function = move_right;
    num_commands++;

    commands[num_commands].command = "turn_left";
    commands[num_commands].function = turn_left;
    num_commands++;

    commands[num_commands].command = "turn_right";
    commands[num_commands].function = turn_right;
    num_commands++;

    commands[num_commands].command = "takeoff";
    commands[num_commands].function = takeoff;
    num_commands++;

    commands[num_commands].command = "land";
    commands[num_commands].function = land;
    num_commands++;

    // Get user input
    char input[MAX_COMMAND_LENGTH];
    while(1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        // Convert to lowercase
        for(int i=0; i<strlen(input); i++) {
            input[i] = tolower(input[i]);
        }

        // Check for matching command
        for(int i=0; i<num_commands; i++) {
            if(strcmp(input, commands[i].command) == 0) {
                // Call function
                commands[i].function();
                break;
            }
        }
    }

    return 0;
}