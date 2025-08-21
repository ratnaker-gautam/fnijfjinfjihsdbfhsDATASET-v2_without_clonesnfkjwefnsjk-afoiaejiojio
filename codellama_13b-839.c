//Code Llama-13B DATASET v1.0 Category: System administration ; Style: detailed
// System Administration Program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE 80
#define MAX_CMD 10

// Structure to store the command and its arguments
struct Command {
    char cmd[MAX_LINE];
    char args[MAX_LINE][MAX_LINE];
    int num_args;
};

// Function to execute a command
void execute_cmd(struct Command *cmd) {
    char *args[cmd->num_args + 1];
    int i;

    for (i = 0; i < cmd->num_args; i++) {
        args[i] = cmd->args[i];
    }
    args[i] = NULL;

    execvp(cmd->cmd, args);
}

// Function to parse a line of input
void parse_line(char *line, struct Command *cmd) {
    char *token;
    int i = 0;

    token = strtok(line, " ");
    while (token != NULL) {
        strcpy(cmd->args[i], token);
        i++;
        token = strtok(NULL, " ");
    }
    cmd->num_args = i;
}

// Main function
int main(void) {
    struct Command cmd;
    char line[MAX_LINE];

    while (1) {
        printf("Enter a command: ");
        fgets(line, MAX_LINE, stdin);
        parse_line(line, &cmd);
        execute_cmd(&cmd);
    }
    return 0;
}