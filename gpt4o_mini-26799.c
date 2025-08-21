//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100
#define HISTORY_SIZE 10

void execute_command(char *input);
void change_directory(char *path);
void print_history(char history[HISTORY_SIZE][MAX_CMD_LEN], int count);
void add_to_history(char history[HISTORY_SIZE][MAX_CMD_LEN], char *command, int *count);
void trim_newline(char *str);

int main() {
    char input[MAX_CMD_LEN];
    char history[HISTORY_SIZE][MAX_CMD_LEN];
    int history_count = 0;

    while (1) {
        printf("myshell> ");
        if (fgets(input, MAX_CMD_LEN, stdin) == NULL) {
            perror("fgets failed");
            continue;
        }
        
        trim_newline(input);
        if (strcmp(input, "exit") == 0) {
            break;
        }

        add_to_history(history, input, &history_count);
        execute_command(input);
    }

    return 0;
}

void execute_command(char *input) {
    char *args[MAX_ARGS];
    int i = 0;
    char *token = strtok(input, " ");

    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;

    if (i == 0) {
        return; // No command entered
    }

    if (strcmp(args[0], "cd") == 0) {
        change_directory(args[1]);
    } else if (strcmp(args[0], "history") == 0) {
        // Printing the history from the calling function is next.
        // To be implemented when getting history from input.
    } else {
        pid_t pid = fork();
        if (pid == 0) { // Child process
            if (execvp(args[0], args) == -1) {
                perror("Command execution failed");
            }
            exit(EXIT_FAILURE);  // Exit child process on command failure
        } else if (pid < 0) {
            perror("Fork failed");
        } else { // Parent process
            wait(NULL); // Wait for the child process to finish
        }
    }
}

void change_directory(char *path) {
    if (path == NULL || strcmp(path, "~") == 0) {
        path = getenv("HOME");
    }
    
    if (chdir(path) != 0) {
        perror("Change directory failed");
    }
}

void print_history(char history[HISTORY_SIZE][MAX_CMD_LEN], int count) {
    for (int i = 0; i < count && i < HISTORY_SIZE; i++) {
        printf("%d: %s\n", i + 1, history[i]);
    }
}

void add_to_history(char history[HISTORY_SIZE][MAX_CMD_LEN], char *command, int *count) {
    if (*count < HISTORY_SIZE) {
        strcpy(history[*count], command);
        (*count)++;
    } else {
        for (int i = 1; i < HISTORY_SIZE; i++) {
            strcpy(history[i - 1], history[i]);
        }
        strcpy(history[HISTORY_SIZE - 1], command);
    }
}

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}