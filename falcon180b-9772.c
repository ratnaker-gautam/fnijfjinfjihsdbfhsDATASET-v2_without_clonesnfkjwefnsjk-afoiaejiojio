//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char *command;
    int frequency;
} Command;

int main() {
    int num_commands = 0;
    Command commands[MAX_COMMANDS];

    FILE *input_file = fopen("boot_commands.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, input_file)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character
        if (num_commands >= MAX_COMMANDS) {
            printf("Error: too many commands.\n");
            return 1;
        }
        commands[num_commands].command = strdup(line);
        commands[num_commands].frequency = 1;
        num_commands++;
    }

    fclose(input_file);

    int i, j;
    for (i = 0; i < num_commands - 1; i++) {
        for (j = i + 1; j < num_commands; j++) {
            if (strcmp(commands[i].command, commands[j].command) == 0) {
                commands[i].frequency += commands[j].frequency;
                commands[j].frequency = 0;
            }
        }
    }

    for (i = 0; i < num_commands; i++) {
        if (commands[i].frequency > 0) {
            printf("%s (%d)\n", commands[i].command, commands[i].frequency);
        }
    }

    return 0;
}