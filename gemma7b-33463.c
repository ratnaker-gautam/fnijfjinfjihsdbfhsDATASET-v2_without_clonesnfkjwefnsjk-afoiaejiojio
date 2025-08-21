//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LEN 256

char cmd_buffer[MAX_CMD_LEN];

int main() {
    char **argv;
    int argc;
    char prompt[] = "$ ";

    while (1) {
        // Print prompt
        printf("%s", prompt);

        // Read command
        fgets(cmd_buffer, MAX_CMD_LEN, stdin);

        // Parse command
        argc = parse_command(cmd_buffer, &argv);

        // Execute command
        if (argc > 0) {
            execvp(argv[0], argv);
        }

        // Display error message
        printf("Error: command not found.\n");
    }

    return 0;
}

int parse_command(char *cmd_buffer, char **argv) {
    // Tokenize command
    char *token = strtok(cmd_buffer, " ");

    // Create argv
    *argv = malloc(sizeof(char *) * (MAX_CMD_LEN + 1));

    int argc = 0;
    while (token) {
        argv[argc++] = token;
        token = strtok(NULL, " ");
    }

    argv[argc] = NULL;

    return argc;
}