//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_LINE 1024  /* Maximum command line size */
#define MAX_ARGS 100   /* Maximum number of arguments */

void execute_command(char **args);
void parse_and_execute(char *input);
int redirect_input(char **args, int *i);
int redirect_output(char **args, int *i);
void handle_pipe(char **args);
void print_prompt();

int main() {
    char input[MAX_LINE];

    while (1) {
        print_prompt();  // Print shell prompt
        if (fgets(input, MAX_LINE, stdin) == NULL) {
            if (feof(stdin)) {  // Check if EOF reached
                printf("\n");
                break;
            }
            perror("fgets failed");
            continue;
        }
        
        // Remove trailing newline
        input[strcspn(input, "\n")] = 0;

        // Parse and execute the input command
        parse_and_execute(input);
    }

    return 0;
}

void print_prompt() {
    printf("mysh> ");
    fflush(stdout);
}

void parse_and_execute(char *input) {
    char *args[MAX_ARGS];
    char *token;
    int i = 0;

    // Tokenize the input string into arguments
    token = strtok(input, " ");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;

    handle_pipe(args);  // Handle piping in commands
}

void handle_pipe(char **args) {
    int pipefd[2], i = 0;

    // If pipe found
    while (args[i] != NULL) {
        if (strcmp(args[i], "|") == 0) {
            args[i] = NULL;  // Split command at pipe
            if (pipe(pipefd) == -1) {
                perror("pipe failed");
                return;
            }

            pid_t pid = fork();
            if (pid == 0) {  // Child process
                dup2(pipefd[1], STDOUT_FILENO);   // Redirect stdout to pipe
                close(pipefd[0]); // Close unused read end
                close(pipefd[1]); // Close write end after using it
                execute_command(args);  // Execute first command
                exit(0);
            } else if (pid > 0) {  // Parent process
                wait(NULL);  // Wait for child to finish
                dup2(pipefd[0], STDIN_FILENO);  // Redirect stdin to read from pipe
                close(pipefd[1]);  // Close unused write end
                i++;  // Move past the pipe
                while (args[i] != NULL && strcmp(args[i], "|") != 0) {
                    i++;
                }
                args[i++] = NULL;  // NULL terminate the second command
                execute_command(args);  // Execute the second command
                return;
            } else {
                perror("fork failed");
                return;
            }
        }
        i++;
    }
    
    execute_command(args);  // No pipe, execute command normally
}

void execute_command(char **args) {
    int i = 0;
    // Handle input redirection
    if (redirect_input(args, &i)) return;
    // Handle output redirection
    if (redirect_output(args, &i)) return;

    pid_t pid = fork();
    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {
            perror("command failed");
            exit(EXIT_FAILURE);
        }
    } else if (pid > 0) {  // Parent process
        wait(NULL);  // Wait for child to finish
    } else {
        perror("fork failed");
    }
}

int redirect_input(char **args, int *i) {
    for (; args[*i] != NULL; (*i)++) {
        if (strcmp(args[*i], "<") == 0) {
            FILE *file = fopen(args[*i + 1], "r");
            if (!file) {
                perror("input redirection failed");
                return 1;  // Fail on input redirection
            }
            dup2(fileno(file), STDIN_FILENO);
            fclose(file);
            args[*i] = NULL;  // Truncate args after '<'
            return 0;  // Success
        }
    }
    return 0;  // No redirection found
}

int redirect_output(char **args, int *i) {
    for (; args[*i] != NULL; (*i)++) {
        if (strcmp(args[*i], ">") == 0) {
            FILE *file = fopen(args[*i + 1], "w");
            if (!file) {
                perror("output redirection failed");
                return 1;  // Fail on output redirection
            }
            dup2(fileno(file), STDOUT_FILENO);
            fclose(file);
            args[*i] = NULL;  // Truncate args after '>'
            return 0;  // Success
        }
    }
    return 0;  // No redirection found
}