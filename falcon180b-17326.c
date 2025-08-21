//Falcon-180B DATASET v1.0 Category: System administration ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_NUM_COMMANDS 100

// structure to hold command and its associated function
typedef struct {
    char *command;
    void (*function)(void);
} Command;

// list of available commands
Command commands[MAX_NUM_COMMANDS];
int num_commands = 0;

// add a new command to the list
void add_command(char *command, void (*function)(void)) {
    if (num_commands >= MAX_NUM_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }

    commands[num_commands].command = strdup(command);
    commands[num_commands].function = function;

    num_commands++;
}

// parse a command line into words
int parse_command_line(char *line, char **words) {
    int num_words = 0;
    char *token = strtok(line, " ");

    while (token!= NULL) {
        words[num_words] = strdup(token);
        num_words++;

        if (num_words >= MAX_COMMAND_LENGTH) {
            printf("Error: Command line too long.\n");
            return -1;
        }

        token = strtok(NULL, " ");
    }

    return num_words;
}

// execute a command
void execute_command(int argc, char **argv) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(argv[0], commands[i].command) == 0) {
            commands[i].function();
            return;
        }
    }

    printf("Error: Unknown command '%s'.\n", argv[0]);
}

// example commands
void example_command1(void) {
    printf("Executing command 1...\n");
}

void example_command2(void) {
    printf("Executing command 2...\n");
}

// main program
int main(int argc, char **argv) {
    // add example commands
    add_command("command1", example_command1);
    add_command("command2", example_command2);

    // parse command line
    int num_words = parse_command_line(argv[0], argv);

    if (num_words < 0) {
        return 1;
    }

    // execute command
    execute_command(num_words, argv);

    return 0;
}