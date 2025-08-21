//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_LINE 1024 /* Maximum input line size */
#define MAX_ARGS 100  /* Maximum number of arguments */

void sigchld_handler(int signo) {
    (void) signo; // Avoid unused parameter warning
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

void parse_input(char *input, char **args) {
    while (*input != '\0') {
        while (*input == ' ') *input++ = '\0'; // Replace spaces with null characters
        *args++ = input; // Save the start of the argument
        while (*input != '\0' && *input != ' ') input++; // Find end of argument
    }
    *args = NULL; // Null-terminate the args array
}

void print_prompt() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd)); // Get current working directory
    printf("%s$ ", cwd); // Print a basic prompt
}

int main() {
    char input[MAX_LINE];      // User input
    char *args[MAX_ARGS];      // Command arguments
    pid_t pid;                 // Process ID
    struct sigaction sa;       // Signal handler setup

    // Setup signal handler to reap zombies
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_SIGINFO;
    sigaction(SIGCHLD, &sa, NULL);

    while (1) { // Main shell loop
        print_prompt(); // Print prompt
        if (!fgets(input, MAX_LINE, stdin)) {
            printf("\n"); // Handle Ctrl+D gracefully
            break;
        }
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        // If no input, continue
        if (strlen(input) == 0) continue;

        parse_input(input, args); // Parse input into arguments

        if (strcmp(args[0], "exit") == 0) { // Exit command
            break;
        }

        // Fork a child process
        if ((pid = fork()) < 0) {
            perror("fork failed");
            continue; // Fork failed, continue prompting
        }

        if (pid == 0) { // Child process
            if (execvp(args[0], args) < 0) {
                perror("exec failed"); // Exec error
                exit(EXIT_FAILURE); // Exit child process
            }
        } else { // Parent process
            waitpid(pid, NULL, 0); // Wait for child to finish
        }
    }

    printf("Exiting shell. Goodbye!\n"); // Goodbye message
    return 0;
}