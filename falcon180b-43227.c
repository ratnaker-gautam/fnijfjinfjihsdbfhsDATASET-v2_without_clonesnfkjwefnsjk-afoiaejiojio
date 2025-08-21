//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_NUM_COMMANDS 50

struct command {
    char *name;
    void (*function)();
};

void fly(void) {
    printf("Flying...\n");
}

void land(void) {
    printf("Landing...\n");
}

void takeoff(void) {
    printf("Taking off...\n");
}

void hover(void) {
    printf("Hovering...\n");
}

int main(int argc, char *argv[]) {
    int num_commands = 0;
    struct command commands[MAX_NUM_COMMANDS];

    commands[num_commands].name = "fly";
    commands[num_commands].function = fly;
    num_commands++;

    commands[num_commands].name = "land";
    commands[num_commands].function = land;
    num_commands++;

    commands[num_commands].name = "takeoff";
    commands[num_commands].function = takeoff;
    num_commands++;

    commands[num_commands].name = "hover";
    commands[num_commands].function = hover;
    num_commands++;

    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        int i;
        for (i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].name) == 0) {
                commands[i].function();
            }
        }

        if (i == num_commands) {
            printf("Invalid command.\n");
        }
    }

    return 0;
}