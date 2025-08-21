//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 100

void print_prompt() {
    printf("my_shell> ");
}

void parse_input(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, " \n");
    while (token != NULL && index < MAX_NUM_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // Null terminate the array of arguments
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("my_shell");
        }
        exit(EXIT_FAILURE); // Exit if execvp fails
    } else if (pid < 0) { // Error forking
        perror("my_shell");
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void print_history(char history[][MAX_INPUT_SIZE], int count) {
    printf("Command History:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s", i + 1, history[i]);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_NUM_ARGS];
    char history[100][MAX_INPUT_SIZE]; // Array to hold command history
    int history_count = 0;

    while (1) {
        print_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on EOF
        }

        // Store command in history
        if (history_count < 100) {
            strcpy(history[history_count++], input);
        } else {
            // Shift history to make room for the new command
            for (int i = 1; i < 100; i++) {
                strcpy(history[i-1], history[i]);
            }
            strcpy(history[99], input);
        }

        // Parse the input to get arguments
        parse_input(input, args);

        // Check if the user wants to exit the shell
        if (args[0] == NULL) {
            continue; // Empty input
        }
        if (strcmp(args[0], "exit") == 0) {
            break; // Exit the shell
        }
        if (strcmp(args[0], "history") == 0) {
            print_history(history, history_count);
            continue; // Handle history separately
        }

        // Execute the command
        execute_command(args);
    }
    
    return 0; // Exit the shell
}