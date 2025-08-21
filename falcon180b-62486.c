//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20
#define MAX_RESPONSE_LENGTH 100

// Function prototypes
int addCommand(char *command);
void executeCommand(char *input);
void printHelp();

int numCommands = 0;
char *commands[MAX_COMMANDS];

int main() {
    char input[MAX_COMMAND_LENGTH];
    char response[MAX_RESPONSE_LENGTH];

    addCommand("turn on");
    addCommand("turn off");
    addCommand("dim");
    addCommand("brighten");
    addCommand("set temperature");

    printHelp();

    while(1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        executeCommand(input);
    }

    return 0;
}

int addCommand(char *command) {
    int i;

    for(i = 0; i < numCommands; i++) {
        if(strcmp(command, commands[i]) == 0) {
            return 0;
        }
    }

    commands[numCommands] = (char*) malloc(strlen(command) + 1);
    strcpy(commands[numCommands], command);

    numCommands++;

    return 1;
}

void executeCommand(char *input) {
    int i;

    for(i = 0; i < numCommands; i++) {
        if(strcmp(input, commands[i]) == 0) {
            printf("Command executed: %s\n", input);
            break;
        }
    }

    if(i == numCommands) {
        printf("Invalid command\n");
    }
}

void printHelp() {
    int i;

    printf("Available commands:\n");

    for(i = 0; i < numCommands; i++) {
        printf("%s\n", commands[i]);
    }
}