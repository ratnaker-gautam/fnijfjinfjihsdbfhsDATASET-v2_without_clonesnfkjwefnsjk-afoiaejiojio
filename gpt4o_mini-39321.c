//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 512
#define MAX_NUM_ARGS 100

void execute_command(char *command) {
    char *args[MAX_NUM_ARGS];
    int arg_count = 0;
    
    // Tokenize the command input
    char *token = strtok(command, " \n");
    while (token != NULL) {
        args[arg_count++] = token;
        token = strtok(NULL, " \n");
    }
    args[arg_count] = NULL; // Last argument must be NULL for execvp

    // Create a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("Failed to fork");
        return;
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Failed to execute command");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void display_prompt() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("%s$ ", cwd);
}

void clear_buffer(char *buffer) {
    memset(buffer, 0, MAX_CMD_LENGTH);
}

int main() {
    char command[MAX_CMD_LENGTH];

    while (1) {
        // Display prompt
        display_prompt();

        // Clear the buffer for new command
        clear_buffer(command);

        // Read the command from the user
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("Failed to read command");
            continue;
        }

        // Exit command
        if (strcmp(command, "exit\n") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        // Execute the command
        execute_command(command);
    }

    return 0;
}