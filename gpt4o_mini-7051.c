//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize user input
void sanitize_input(char *input, size_t size) {
    for (size_t i = 0; i < size; i++) {
        if (input[i] == '\0') break; // Stop if we reach null terminator

        if (!isprint(input[i]) || input[i] == ';' || input[i] == '&' || input[i] == '|') {
            input[i] = ' '; // Replace invalid characters with space
        }
    }
}

// Function to read user input safely
void read_input(char *buffer, size_t size) {
    printf("Enter your input: ");
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove the trailing newline character
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

// Function to display the sanitized input
void display_sanitized_output(const char *input) {
    printf("Sanitized input: %s\n", input);
}

int main() {
    char user_input[MAX_INPUT_SIZE];

    read_input(user_input, sizeof(user_input)); // Get user input
    printf("Original input: %s\n", user_input); // Print original input

    // Sanitize the input
    sanitize_input(user_input, sizeof(user_input));
    
    display_sanitized_output(user_input); // Show sanitized output

    // Example usage
    printf("\nYou can enter a location for a command:\n");
    char command[MAX_INPUT_SIZE] = "ls "; // Our default command is 'ls'
    
    // Combining sanitized input with a command (example: executing `ls <user_input>`)
    strncat(command, user_input, sizeof(command) - strlen(command) - 1);
    printf("Constructed command: %s\n", command);
    
    // To execute the command safely, invoke execvp using fork()
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        char *args[] = {"sh", "-c", command, NULL};
        execvp(args[0], args);
        // If execvp fails
        perror("execvp failed");
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // Fork failed
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        wait(NULL); // Wait for child process to finish
    }
    
    return 0;
}