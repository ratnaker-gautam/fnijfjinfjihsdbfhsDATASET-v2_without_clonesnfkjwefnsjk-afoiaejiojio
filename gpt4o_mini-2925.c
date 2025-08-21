//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_LINE 1024 /* Maximum length of command */
#define MAX_ARGS 100 /* Maximum number of arguments */

void execute_command(char **args);
void parse_command(char *input, char **args);
void handle_pipe(char *input);
void sigchld_handler(int s);

int main() {
    char input[MAX_LINE]; /* Command input from user */
    char *args[MAX_ARGS]; /* Command split into arguments */
    
    // Handle SIGCHLD to prevent zombie processes
    struct sigaction sa;
    sa.sa_handler = sigchld_handler; 
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, NULL);

    while (1) {
        printf("myshell> "); /* Display prompt */
        fflush(stdout);

        /* Read input */
        if (fgets(input, MAX_LINE, stdin) == NULL) {
            printf("\n"); /* Handle EOF gracefully */
            exit(0);
        }
        
        // Remove the newline character
        input[strcspn(input, "\n")] = 0;

        // Handle piping if present
        if (strchr(input, '|')) {
            handle_pipe(input);
            continue;
        }

        // Parse the command
        parse_command(input, args);

        // If no valid command, continue
        if (args[0] == NULL) {
            continue;
        }
        
        // Execute the command
        execute_command(args);
    }

    return 0;
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    // Fork a child process
    if ((pid = fork()) == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("exec");
        }
        exit(EXIT_FAILURE);
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_command(char *input, char **args) {
    int i = 0;
    char *token = strtok(input, " ");

    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the args array
}

void handle_pipe(char *input) {
    int pipe_fd[2];
    pid_t pid1, pid2;
    char *command1[MAX_ARGS];
    char *command2[MAX_ARGS];
    
    // Split the input at the pipe
    char *pipe_token = strtok(input, "|");
    parse_command(pipe_token, command1);
    
    pipe_token = strtok(NULL, "|");
    parse_command(pipe_token, command2);

    // Create a pipe
    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        return;
    }

    if ((pid1 = fork()) == 0) { // Child 1
        dup2(pipe_fd[1], STDOUT_FILENO); // Redirect stdout to pipe
        close(pipe_fd[0]); // Close read end
        close(pipe_fd[1]); // Close write end
        execvp(command1[0], command1);
        perror("exec");
        exit(EXIT_FAILURE);
    } else {
        if ((pid2 = fork()) == 0) { // Child 2
            dup2(pipe_fd[0], STDIN_FILENO); // Redirect stdin to pipe
            close(pipe_fd[1]); // Close write end
            close(pipe_fd[0]); // Close read end
            execvp(command2[0], command2);
            perror("exec");
            exit(EXIT_FAILURE);
        }
    }

    close(pipe_fd[0]); // Close both ends in the parent
    close(pipe_fd[1]);
    waitpid(pid1, NULL, 0); // Wait for both children
    waitpid(pid2, NULL, 0);
}

void sigchld_handler(int s) {
    // Reap all dead processes
    while (waitpid(-1, NULL, WNOHANG) > 0);
}