//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10

typedef struct {
    char *command;
    void (*function)(void);
} Command;

void moveForward(void);
void moveBackward(void);
void turnLeft(void);
void turnRight(void);

int main(void) {
    Command commands[MAX_COMMANDS];
    int numCommands = 0;

    commands[numCommands++] = (Command) {"moveForward", moveForward};
    commands[numCommands++] = (Command) {"moveBackward", moveBackward};
    commands[numCommands++] = (Command) {"turnLeft", turnLeft};
    commands[numCommands++] = (Command) {"turnRight", turnRight};

    char input[100];
    while (1) {
        printf("Enter command: ");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (int i = 0; i < numCommands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                (*commands[i].function)();
                break;
            }
        }
    }

    return 0;
}

void moveForward(void) {
    printf("Moving forward...\n");
}

void moveBackward(void) {
    printf("Moving backward...\n");
}

void turnLeft(void) {
    printf("Turning left...\n");
}

void turnRight(void) {
    printf("Turning right...\n");
}