//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_LINE 1024    // Maximum length of command
#define TOK_DELIM " \t\r\n"  // Token delimiter

// Function to execute built-in commands
int execute_builtin(char **args);

// Function to process a single command
void execute_command(char **args);

// Function to read a line of input
char *read_line(void);

// Function to split a line into tokens
char **split_line(char *line);

// Main shell loop
void shell_loop(void);

int main(int argc, char **argv) {
    // Start the shell loop
    shell_loop();
    return 0;
}

void shell_loop(void) {
    char *line;
    char **args;
    int status;

    // Loop until user exits
    do {
        printf("> "); // Prompt
        line = read_line(); // Read command
        args = split_line(line); // Split into tokens
        execute_command(args); // Execute command

        free(line); // Free the line buffer
        free(args); // Free the arguments array
    } while (1);
}

char *read_line(void) {
    char *line = NULL;
    size_t bufsize = 0;

    // getline allocates a buffer to store the input
    if (getline(&line, &bufsize, stdin) == -1) {
        if (feof(stdin)) { // If EOF is encountered
            exit(EXIT_SUCCESS); // Exit the shell
        } else {
            perror("getline");
            exit(EXIT_FAILURE);
        }
    }
    return line;
}

char **split_line(char *line) {
    int bufsize = 64; // Initial size of tokens
    int position = 0;
    char **tokens = malloc(bufsize * sizeof(char*)); // Allocate memory for tokens
    char *token;

    if (!tokens) {
        fprintf(stderr, "allocation error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, TOK_DELIM);
    while (token != NULL) {
        tokens[position++] = token; // Store token
        if (position >= bufsize) { // Reallocate if buffer is full
            bufsize += bufsize;
            tokens = realloc(tokens, bufsize * sizeof(char*));
            if (!tokens) {
                fprintf(stderr, "allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
        token = strtok(NULL, TOK_DELIM);
    }
    tokens[position] = NULL; // Null-terminate the list of tokens
    return tokens;
}

void execute_command(char **args) {
    if (args[0] == NULL) {
        return; // No command entered
    }
    
    // Built-in commands
    if (execute_builtin(args)) {
        return;
    }

    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("shell");
        }
        exit(EXIT_FAILURE); // Exit child process if exec fails
    } else if (pid < 0) {
        perror("shell");
    } else {
        do {
            wpid = waitpid(pid, &status, WUNTRACED); // Parent process waits
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

int execute_builtin(char **args) {
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd failed");
            }
        }
        return 1; // Indicate that a built-in command was executed
    } else if (strcmp(args[0], "exit") == 0) {
        exit(EXIT_SUCCESS);
    } else if (strcmp(args[0], "help") == 0) {
        printf("Built-in commands:\n");
        printf("cd <directory>  - Change the current directory\n");
        printf("exit            - Exit the shell\n");
        printf("help            - Show this help message\n");
        return 1;
    }
    return 0; // Indicate that no built-in command was executed
}