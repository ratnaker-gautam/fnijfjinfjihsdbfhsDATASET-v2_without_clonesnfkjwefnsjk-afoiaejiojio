//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100
#define MAX_ARG_COUNT 10

void parse_command(char *cmd, char **args) {
    while (*cmd != '\0') {
        while (*cmd == ' ') cmd++; // Skip spaces
        if (*cmd == '\0') break;    // Break if end of command
        char *start = cmd;
        while (*cmd != ' ' && *cmd != '\0') cmd++; // Get command argument
        if (*cmd != '\0') *cmd++ = '\0'; // Null terminate the string
        *args++ = start; // Store argument
    }
    *args = NULL; // End of arguments
}

void execute_command(char **args) {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    }
    else { // Parent process
        wait(NULL); // Wait for child to finish
    }
}

void print_prompt() {
    printf("simple_shell> ");
}

int main() {
    char cmd[MAX_CMD_LEN];
    char *args[MAX_ARG_COUNT];

    while (1) {
        print_prompt();
        if (!fgets(cmd, sizeof(cmd), stdin)) {
            break; // Exit on EOF
        }
        
        // Remove the trailing newline character
        cmd[strcspn(cmd, "\n")] = 0; 

        if (strcmp(cmd, "exit") == 0) {
            break; // Exit shell
        }

        parse_command(cmd, args);
        execute_command(args);
    }
    return 0;
}