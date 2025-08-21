//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

void execute_command(char *cmd);
void parse_command(char *cmd, char **args);
void shell_loop();

int main() {
    shell_loop();
    return 0;
}

// Function to execute a command
void execute_command(char *cmd) {
    char *args[MAX_ARGS];
    pid_t pid, wpid;
    int status;

    parse_command(cmd, args);
    
    if (args[0] == NULL) {
        // No command entered
        return;
    }

    pid = fork();

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Error forking");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

// Function to parse the command and separate it into arguments
void parse_command(char *cmd, char **args) {
    while (*cmd != '\0') {
        while (*cmd == ' ') cmd++;  // Skip spaces
        *args++ = cmd;               // Save the start of the command
        while (*cmd != ' ' && *cmd != '\0') cmd++;  // Skip until space or null
        if (*cmd != '\0') {
            *cmd++ = '\0';           // Null terminate the string
        }
    }
    *args = NULL; // Null terminate the array of arguments
}

// Function to create a recursive shell loop that allows the user to continue until they exit
void shell_loop() {
    char cmd[MAX_CMD_LEN];

    while (1) {
        printf("myshell> ");
        // Take input command
        if (fgets(cmd, sizeof(cmd), stdin) == NULL) {
            perror("Input error");
            continue;
        }

        // Remove newline character
        cmd[strcspn(cmd, "\n")] = 0;

        // Exit command
        if (strcmp(cmd, "exit") == 0) {
            printf("Exiting shell.\n");
            break;
        }

        // Execute the command recursively
        execute_command(cmd);
    }
}