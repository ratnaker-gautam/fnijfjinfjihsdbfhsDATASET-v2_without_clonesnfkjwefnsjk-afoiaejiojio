//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ARGS 16
#define MAX_COMMANDS 128

// Cyberpunk-style command prompt
void prompt() {
    printf("\n[cyberpunk@netrun:~]$ ");
}

// Parse command line arguments
int parse_args(char *line, char *args[]) {
    char *ptr = strtok(line, " ");
    int i = 0;
    while (ptr != NULL) {
        args[i++] = ptr;
        ptr = strtok(NULL, " ");
    }
    args[i] = NULL;
    return i;
}

// Execute a command
int execute_command(char *args[]) {
    pid_t pid = fork();
    if (pid == 0) {
        execvp(args[0], args);
        exit(1);
    } else {
        waitpid(pid, NULL, 0);
    }
    return 0;
}

// Main function
int main() {
    char line[MAX_COMMANDS];
    char *args[MAX_ARGS];

    while (1) {
        prompt();
        fgets(line, MAX_COMMANDS, stdin);

        // Exit the shell if the user types "exit"
        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        // Parse the command line arguments
        int num_args = parse_args(line, args);

        // Execute the command
        execute_command(args);
    }

    return 0;
}