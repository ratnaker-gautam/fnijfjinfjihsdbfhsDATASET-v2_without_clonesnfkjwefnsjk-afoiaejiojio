//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100
#define MAX_ARG_COUNT 10

void execute_command(char *cmd);
void parse_command(char *cmd, char **args);
void cd_command(char **args);

int main() {
    char command[MAX_CMD_LEN];

    printf("Welcome to My Simple Shell!\n");
    
    while (1) {
        printf("myshell> ");
        // Get input command from user
        if (!fgets(command, sizeof(command), stdin)) {
            break; // Break on EOF
        }

        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        // Check for built-in commands
        if (strcmp(command, "exit") == 0) {
            printf("Exiting shell...\n");
            break;
        } else if (strncmp(command, "cd", 2) == 0) {
            char *args[MAX_ARG_COUNT] = {0};
            parse_command(command, args);
            cd_command(args);
            continue;
        }

        // Execute the command
        execute_command(command);
    }

    return 0;
}

void execute_command(char *cmd) {
    pid_t pid, wpid;
    int status;

    // Parse the command into arguments
    char *args[MAX_ARG_COUNT] = {0};
    parse_command(cmd, args);

    // Fork a child process
    if ((pid = fork()) == -1) {
        perror("Fork failed");
        return;
    }

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE); // Exit child if exec failed
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_command(char *cmd, char **args) {
    char *token = strtok(cmd, " ");
    int index = 0;

    while (token != NULL && index < MAX_ARG_COUNT - 1) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }

    args[index] = NULL; // Last argument must be NULL
}

void cd_command(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("cd failed");
        }
    }
}