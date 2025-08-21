//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100
#define MAX_ARG 10

// Function to parse the command and arguments
void parse_input(char* input, char** args) {
    int position = 0;
    char* token;
    
    token = strtok(input, " \n");
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Last element must be NULL for execvp
}

// Function to execute the command
void execute_command(char** args) {
    pid_t pid, wpid;
    int status;

    pid = fork(); // Create a child process
    if (pid == 0) {
        // In the child process
        if (execvp(args[0], args) == -1) {
            perror("shell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("shell");
    } else {
        // In the parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

// Function to display the prompt
void display_prompt() {
    printf("mathshell> ");
}

// Main loop for the shell
int main() {
    char input[MAX_CMD_LEN];
    char* args[MAX_ARG_LEN];

    while (1) {
        display_prompt(); // Show the prompt

        // Read the input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break; // Exit on Ctrl+D
        }

        // Ignore empty input
        if (strcmp(input, "\n") == 0) {
            continue;
        }

        parse_input(input, args); // Parse command

        // Check for built-in command "exit"
        if (strcmp(args[0], "exit") == 0) {
            break; // Exit the shell
        }

        // Execute the command
        execute_command(args);
    }

    return 0;
}