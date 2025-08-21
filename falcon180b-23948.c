//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_COMMAND_LENGTH 64

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int (*handler)(char *command);
} Command;

int turnOnLight(char *command) {
    printf("Turning on the light\n");
    return TRUE;
}

int turnOffLight(char *command) {
    printf("Turning off the light\n");
    return TRUE;
}

int dimLight(char *command) {
    printf("Dimming the light\n");
    return TRUE;
}

int brightenLight(char *command) {
    printf("Brightening the light\n");
    return TRUE;
}

int setLightColor(char *command) {
    printf("Setting the light color\n");
    return TRUE;
}

int main() {
    Command commands[] = {
        {"turn on", turnOnLight},
        {"turn off", turnOffLight},
        {"dim", dimLight},
        {"brighten", brightenLight},
        {"set color", setLightColor}
    };

    int numCommands = sizeof(commands) / sizeof(Command);

    char input[MAX_COMMAND_LENGTH];
    while (TRUE) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        int i;
        for (i = 0; i < numCommands; i++) {
            if (strcmp(commands[i].command, input) == 0) {
                if (commands[i].handler(input) == FALSE) {
                    printf("Invalid command\n");
                }
                break;
            }
        }

        if (i == numCommands) {
            printf("Unknown command\n");
        }
    }

    return 0;
}