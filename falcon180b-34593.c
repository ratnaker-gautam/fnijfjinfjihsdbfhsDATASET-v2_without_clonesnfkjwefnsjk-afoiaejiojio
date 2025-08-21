//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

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
    printf("The drone is going up.\n");
}

void down(void) {
    printf("The drone is going down.\n");
}

int main(int argc, char **argv) {
    command_t commands[MAX_COMMANDS] = {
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

    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        int i;
        for (i = 0; i < MAX_COMMANDS; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                (*commands[i].function)();
                break;
            }
        }

        if (i == MAX_COMMANDS) {
            printf("Invalid command.\n");
        }
    }

    return 0;
}