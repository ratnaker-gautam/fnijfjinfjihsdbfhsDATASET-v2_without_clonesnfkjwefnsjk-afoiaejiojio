//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100

void handle_sigchld(int sig) {
    // Reap the terminated child processes
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

void execute_command(char *input) {
    char *args[MAX_NUM_ARGS];
    char *token;
    int i = 0;

    // Tokenizing the input command into arguments
    token = strtok(input, " \n");
    while (token != NULL && i < MAX_NUM_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL; // Null-terminate the array of arguments

    if (i == 0) {
        // Empty command, return
        return;
    }
    if (strcmp(args[0], "exit") == 0) {
        // Exit command
        printf("Exiting shell...\n");
        exit(0);
    }

    // Forking a child process to execute the command
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        // Inside the child process
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            exit(EXIT_FAILURE);
        }
    } else {
        // Inside the parent process
        wait(NULL); // Wait for the child to finish
    }
}

void display_prompt() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("%s$ ", cwd); // Display the current working directory
}

int main() {
    char command[MAX_CMD_LENGTH];

    // Set up signal handler for reaping zombies
    struct sigaction sa;
    sa.sa_handler = handle_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, NULL);

    printf("Welcome to my custom Unix-like shell!\n");

    while (1) {
        display_prompt(); // Show the prompt

        // Read a command from stdin
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("fgets");
            break;
        }

        // Execute the command
        execute_command(command);
    }

    return 0;
}