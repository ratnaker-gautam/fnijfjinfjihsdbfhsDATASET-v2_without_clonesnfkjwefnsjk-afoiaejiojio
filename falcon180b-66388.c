//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 1000
#define MAX_ARG_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define DELIM " "

typedef struct {
    char *command;
    char **args;
    int num_args;
} command_t;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <boot_script>\n", argv[0]);
        exit(1);
    }

    FILE *script_file = fopen(argv[1], "r");
    if (script_file == NULL) {
        printf("Error: Could not open script file.\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int line_num = 0;
    int num_commands = 0;
    command_t *commands = (command_t *)malloc(MAX_COMMANDS * sizeof(command_t));

    while (fgets(line, MAX_LINE_LENGTH, script_file)!= NULL) {
        line_num++;

        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Skip empty lines and comments
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        // Parse command and arguments from line
        char *command_start = line;
        char *token = strtok(command_start, DELIM);
        commands[num_commands].command = strdup(token);
        commands[num_commands].num_args = 0;

        while ((token = strtok(NULL, DELIM))!= NULL) {
            if (commands[num_commands].num_args >= MAX_ARG_LENGTH) {
                printf("Error: Too many arguments for command on line %d.\n", line_num);
                exit(1);
            }
            commands[num_commands].args[commands[num_commands].num_args++] = strdup(token);
        }

        num_commands++;

        if (num_commands >= MAX_COMMANDS) {
            printf("Error: Too many commands in script.\n");
            exit(1);
        }
    }

    fclose(script_file);

    // Execute commands in script
    for (int i = 0; i < num_commands; i++) {
        printf("Executing command: %s\n", commands[i].command);
        system(commands[i].command);
    }

    for (int i = 0; i < num_commands; i++) {
        for (int j = 0; j < commands[i].num_args; j++) {
            free(commands[i].args[j]);
        }
        free(commands[i].args);
        free(commands[i].command);
    }
    free(commands);

    return 0;
}