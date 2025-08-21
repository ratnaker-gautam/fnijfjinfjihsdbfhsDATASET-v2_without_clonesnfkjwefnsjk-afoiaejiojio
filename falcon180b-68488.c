//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 80

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int frequency;
} Command;

void readCommands(Command commands[], int numCommands) {
    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    int i = 0;

    fp = fopen("commands.txt", "r");

    if (fp == NULL) {
        printf("Error opening commands file.\n");
        exit(1);
    }

    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        strcpy(commands[i].command, line);
        i++;
    }

    fclose(fp);

    for (int j = 0; j < i; j++) {
        commands[j].frequency = 0;
    }
}

void executeCommand(char command[]) {
    system(command);
}

int main() {
    Command commands[MAX_COMMANDS];
    int numCommands;

    readCommands(commands, MAX_COMMANDS);

    while (1) {
        printf("Enter a command: ");
        scanf("%s", commands[0].command);

        executeCommand(commands[0].command);

        for (int i = 0; i < MAX_COMMANDS; i++) {
            if (strcmp(commands[i].command, commands[0].command) == 0) {
                commands[i].frequency++;
            }
        }

        int maxFrequency = commands[0].frequency;

        for (int i = 1; i < MAX_COMMANDS; i++) {
            if (commands[i].frequency > maxFrequency) {
                maxFrequency = commands[i].frequency;
            }
        }

        for (int i = 0; i < MAX_COMMANDS; i++) {
            if (commands[i].frequency == maxFrequency) {
                strcpy(commands[0].command, commands[i].command);
                break;
            }
        }
    }

    return 0;
}