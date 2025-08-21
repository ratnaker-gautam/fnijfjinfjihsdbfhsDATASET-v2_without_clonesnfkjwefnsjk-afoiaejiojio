//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 10

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int (*function)(void);
} command_t;

void fly(void) {
    printf("Drone is flying...\n");
}

void land(void) {
    printf("Drone is landing...\n");
}

void takeoff(void) {
    printf("Drone is taking off...\n");
}

void left(void) {
    printf("Drone is turning left...\n");
}

void right(void) {
    printf("Drone is turning right...\n");
}

void forward(void) {
    printf("Drone is moving forward...\n");
}

void backward(void) {
    printf("Drone is moving backward...\n");
}

void up(void) {
    printf("Drone is moving up...\n");
}

void down(void) {
    printf("Drone is moving down...\n");
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    command_t commands[MAX_COMMANDS] = {{"fly", fly}, {"land", land}, {"takeoff", takeoff}, {"left", left}, {"right", right}, {"forward", forward}, {"backward", backward}, {"up", up}, {"down", down}};
    int num_commands = sizeof(commands) / sizeof(command_t);

    printf("Enter commands separated by spaces:\n");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        for (int i = 0; i < num_commands; i++) {
            if (strcmp(token, commands[i].command) == 0) {
                commands[i].function();
            }
        }
        token = strtok(NULL, " ");
    }

    return 0;
}