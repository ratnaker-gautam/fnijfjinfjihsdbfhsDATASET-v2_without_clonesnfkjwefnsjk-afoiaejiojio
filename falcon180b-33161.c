//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)(void);
} command_t;

void fly(void) {
    printf("Drone is flying...\n");
}

void land(void) {
    printf("Drone is landing...\n");
}

void forward(void) {
    printf("Drone is moving forward...\n");
}

void backward(void) {
    printf("Drone is moving backward...\n");
}

void left(void) {
    printf("Drone is moving left...\n");
}

void right(void) {
    printf("Drone is moving right...\n");
}

void up(void) {
    printf("Drone is moving up...\n");
}

void down(void) {
    printf("Drone is moving down...\n");
}

int main(int argc, char *argv[]) {
    int i, j;
    char input[MAX_COMMAND_LENGTH];
    command_t commands[MAX_COMMANDS] = {{"fly", &fly}, {"land", &land}, {"forward", &forward}, {"backward", &backward}, {"left", &left}, {"right", &right}, {"up", &up}, {"down", &down}};

    printf("Drone Remote Control\n");
    printf("Enter commands:\n");

    for (i = 0; i < MAX_COMMANDS; i++) {
        printf("%s - %s\n", commands[i].command, commands[i].function? "Registered" : "Not registered");
    }

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (i = 0; i < MAX_COMMANDS; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }

        if (i == MAX_COMMANDS) {
            printf("Command not found\n");
        }
    }

    return 0;
}