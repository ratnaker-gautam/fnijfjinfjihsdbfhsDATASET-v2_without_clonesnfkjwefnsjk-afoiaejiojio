//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COMMANDS 100

typedef struct {
    char command[MAX_LINE_LENGTH];
    int line_num;
} command_t;

void add_command(command_t *commands, int num_commands, char *command) {
    if (num_commands >= MAX_COMMANDS) {
        fprintf(stderr, "Error: Too many commands\n");
        exit(1);
    }
    strcpy(commands[num_commands].command, command);
    commands[num_commands].line_num = num_commands;
    num_commands++;
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    int line_num = 0;
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        line_num++;
        if (line[0]!= '#') {
            add_command(commands, num_commands, line);
        }
    }

    fclose(input_file);

    printf("Total number of commands: %d\n", num_commands);
    for (int i = 0; i < num_commands; i++) {
        printf("%d: %s\n", commands[i].line_num, commands[i].command);
    }

    return 0;
}