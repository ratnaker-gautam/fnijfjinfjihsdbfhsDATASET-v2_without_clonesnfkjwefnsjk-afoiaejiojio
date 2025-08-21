//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_HISTORY 100

void clear_input_buffer() {
    while (getchar() != '\n');
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Fork failed");
    } else {
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("cd failed");
    }
}

void print_history(char history[][MAX_CMD_LENGTH], int history_count) {
    for (int i = 0; i < history_count; i++) {
        printf("%d: %s\n", i + 1, history[i]);
    }
}

int main() {
    char command[MAX_CMD_LENGTH];
    char *args[MAX_ARG_LENGTH];
    char history[MAX_HISTORY][MAX_CMD_LENGTH];
    int history_count = 0;

    printf("*** Welcome to My Exciting Shell! ***\n");
    
    while (1) {
        printf(">> "); // Prompt
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break; // Exit on EOF
        }

        // Remove trailing newline
        command[strcspn(command, "\n")] = 0;

        if (strlen(command) == 0) {
            continue; // Ignore empty commands
        }

        // Store command in history
        if (history_count < MAX_HISTORY) {
            strcpy(history[history_count++], command);
        } else {
            // If history is full, shift and add new command
            for (int i = 1; i < MAX_HISTORY; i++) {
                strcpy(history[i - 1], history[i]);
            }
            strcpy(history[MAX_HISTORY - 1], command);
        }

        // Tokenize the command
        char *token = strtok(command, " ");
        int arg_count = 0;

        while (token != NULL) {
            args[arg_count++] = token;
            token = strtok(NULL, " ");
        }
        args[arg_count] = NULL; // Null-terminate the argument list

        // Handle built-in commands
        if (arg_count > 0) {
            if (strcmp(args[0], "exit") == 0) {
                break; // Exit the shell
            } else if (strcmp(args[0], "cd") == 0 && arg_count > 1) {
                change_directory(args[1]);
                continue;
            } else if (strcmp(args[0], "history") == 0) {
                print_history(history, history_count);
                continue;
            }
        }

        // Execute external command
        execute_command(args);
    }

    printf("Exiting the shell. Thank you for using My Exciting Shell!\n");
    return 0;
}