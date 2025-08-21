//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COMMANDS 1000

// Struct to hold command and frequency
typedef struct {
    char command[MAX_LINE_LENGTH];
    int frequency;
} CommandFrequency;

// Function prototypes
void readCommands(CommandFrequency commands[], int* numCommands);
void printFrequencyTable(CommandFrequency commands[], int numCommands);
void sortCommands(CommandFrequency commands[], int numCommands);

int main() {
    CommandFrequency commands[MAX_COMMANDS];
    int numCommands = 0;

    readCommands(commands, &numCommands);
    printFrequencyTable(commands, numCommands);
    sortCommands(commands, numCommands);

    return 0;
}

// Reads commands from standard input and stores them in an array
void readCommands(CommandFrequency commands[], int* numCommands) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (*numCommands >= MAX_COMMANDS) {
            printf("Error: Too many commands.\n");
            exit(1);
        }
        strcpy(commands[*numCommands].command, line);
        (*numCommands)++;
    }
}

// Prints a frequency table of the commands
void printFrequencyTable(CommandFrequency commands[], int numCommands) {
    printf("Command\tFrequency\n");
    for (int i = 0; i < numCommands; i++) {
        printf("%s\t%d\n", commands[i].command, commands[i].frequency);
    }
}

// Sorts the commands by frequency in descending order
void sortCommands(CommandFrequency commands[], int numCommands) {
    for (int i = 0; i < numCommands - 1; i++) {
        for (int j = i + 1; j < numCommands; j++) {
            if (commands[j].frequency > commands[i].frequency) {
                CommandFrequency temp = commands[i];
                commands[i] = commands[j];
                commands[j] = temp;
            }
        }
    }
}