//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define DELIM " \n"

// Function declaration
void prompt();
void handle_shell_command(char *input);
void parse_input(char *input, char **args);
void execute_command(char **args);
void change_directory(char *path);
void display_exit_message();

int main() {
    char input[MAX_INPUT_SIZE];

    while (1) {
        prompt();  // Display the prompt

        // Read user input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // If the input is empty or just a newline, continue to the next iteration
        if (strlen(input) <= 1) {
            continue;
        }

        // Handle the command
        handle_shell_command(input);
    }

    return 0;
}

void prompt() {
    printf("MindBenderShell> ");
}

void handle_shell_command(char *input) {
    char *args[MAX_ARG_SIZE];
    parse_input(input, args);

    // If the first argument is empty, return
    if (args[0] == NULL) {
        return;
    }

    // Handle special commands
    if (strcmp(args[0], "exit") == 0) {
        display_exit_message();
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        change_directory(args[1]);
    } else {
        execute_command(args);
    }
}

void parse_input(char *input, char **args) {
    int position = 0;
    char *token = strtok(input, DELIM);

    // Tokenize the input and store the tokens in args
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, DELIM);
    }
    
    args[position] = NULL;  // Null-terminate the argument list
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == -1) {
        perror("fork failed");
        return;
    }

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("execution failed");
        }
        exit(EXIT_FAILURE);
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void change_directory(char *path) {
    if (path == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else if (chdir(path) != 0) {
        perror("cd failed");
    }
}

void display_exit_message() {
    printf("Leaving the realm of MindBenderShell. Until next time!\n");
}