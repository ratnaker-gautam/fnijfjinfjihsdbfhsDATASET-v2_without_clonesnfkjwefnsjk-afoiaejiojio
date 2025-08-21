//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 100

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork(); // Create a new process
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("shocked-shell"); // Print error message if exec fails
        }
        exit(EXIT_FAILURE); // Exit child process
    } else if (pid < 0) {
        perror("shocked-shell"); // Print error if fork fails
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED); // Wait for child process to finish
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_input(char *input, char **args) {
    char *token;
    int position = 0;

    token = strtok(input, " \n"); // Tokenize the input string by spaces and newline
    while (token != NULL) {
        args[position++] = token; // Store each token as an argument
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Null-terminate the arguments
}

int main() {
    char input[MAX_INPUT_SIZE]; // Buffer for user input
    char *args[MAX_ARGS];       // Array to hold command arguments
    char *welcome_msg = "Welcome to the SHOCKED SHELL! Type 'exit' to quit.";
    char *look_around = "Wow! You've entered a command shell! Type commands.";
    int running = 1;

    printf("%s\n", welcome_msg);       // Print welcome message
    printf("%s\n", look_around);        // Print description

    while (running) {
        printf(">>> "); // Prompt for user input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("shocked-shell");
            continue; // Skip to the next loop iteration
        }

        // Input parsing and command execution
        if (strncmp(input, "exit", 4) == 0) {
            running = 0; // Set flag to stop the loop
            printf("Exiting SHOCKED SHELL. Goodbye!\n");
            continue; // Go to next iteration before ending
        }

        parse_input(input, args); // Parse the user input
        if (args[0] != NULL) {
            execute_command(args); // Execute the command
        } else {
            printf("No command entered! Please try again.\n");
        }
    }

    return EXIT_SUCCESS; // Program finished successfully
}