//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LEN 1024

char cmd_buffer[MAX_CMD_LEN];

void parse_command() {
    char *cmd_ptr = cmd_buffer;
    char *arg_ptr = NULL;

    // Eat white space and get the command
    while (*cmd_ptr && isspace(*cmd_ptr)) {
        cmd_ptr++;
    }

    // Get the arguments
    arg_ptr = cmd_ptr;
    while (*arg_ptr && !isspace(*arg_ptr)) {
        arg_ptr++;
    }

    // Null-terminate the arguments
    *arg_ptr = NULL;

    // Echo the command and arguments
    printf("Command: %s", cmd_ptr);
    printf("Arguments: ");
    for (char *arg = arg_ptr; arg; arg++) {
        printf("%s ", arg);
    }
    printf("\n");
}

int main() {
    // Enter the shell loop
    while (1) {
        // Print the prompt
        printf("$ ");

        // Get the command
        fgets(cmd_buffer, MAX_CMD_LEN, stdin);

        // Parse the command
        parse_command();
    }

    return 0;
}