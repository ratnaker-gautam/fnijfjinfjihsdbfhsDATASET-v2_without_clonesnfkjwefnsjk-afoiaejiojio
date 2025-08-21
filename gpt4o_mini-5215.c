//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100

void parse_command(char *cmd, char **args) {
    while (*cmd != '\0') {
        while (*cmd == ' ') {
            *cmd++ = '\0';
        }
        *args++ = cmd;
        while (*cmd != '\0' && *cmd != ' ') {
            cmd++;
        }
    }
    *args = NULL; // NULL-terminate the args array
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == -1) {
        perror("fork");
        return;
    }

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("execvp");
        }
        exit(EXIT_FAILURE);
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void print_prompt() {
    printf("mysh> ");
}

int main() {
    char command[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    while (1) {
        print_prompt();
        if (!fgets(command, sizeof(command), stdin)) {
            break; // Exit on EOF
        }
        
        // Remove newline character at the end, if present
        command[strcspn(command, "\n")] = 0;

        // Check for empty command
        if (strlen(command) == 0) {
            continue;
        }

        parse_command(command, args);
        execute_command(args);
    }

    return 0;
}