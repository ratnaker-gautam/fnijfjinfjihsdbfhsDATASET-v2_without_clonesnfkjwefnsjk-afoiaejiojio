//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_NUM_COMMANDS 100

// Function to print welcome message
void print_welcome() {
    printf("🎉 Welcome to Happy Shell! 🎉\n");
    printf("Type 'exit' to leave this happy place!\n");
    printf("Commands are fun! Let's explore! 🚀\n\n");
}

// Function to read a command from the user
void read_command(char* command) {
    printf("👷 HappyShell> ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);
    command[strcspn(command, "\n")] = 0; // Remove the newline character
}

// Function to tokenize command input into separate arguments
int tokenize_command(char* command, char** arguments) {
    int i = 0;
    arguments[i] = strtok(command, " ");
    while (arguments[i] != NULL && i < MAX_NUM_COMMANDS) {
        i++;
        arguments[i] = strtok(NULL, " ");
    }
    return i; // Return the number of arguments
}

// Function to execute built-in commands
void execute_builtin_command(char** arguments) {
    if (strcmp(arguments[0], "exit") == 0) {
        printf("👋 Exiting Happy Shell. Have a great day! 🌞\n");
        exit(0);
    } else {
        printf("🚫 Sorry, '%s' is not a built-in command.\n", arguments[0]);
    }
}

// Function to execute an external command
void execute_external_command(char** arguments) {
    pid_t pid = fork(); // Create a child process

    if (pid < 0) {
        printf("😱 Fork failed!\n");
        return;
    } else if (pid == 0) {
        // In child process
        if (execvp(arguments[0], arguments) < 0) {
            printf("😢 Command '%s' not found! Please try again!\n", arguments[0]);
            exit(1); // Exit child process
        }
    } else {
        // In parent process
        wait(NULL); // Wait for child to finish
    }
}

// Main function for the Happy Shell
int main() {
    char command[MAX_COMMAND_LENGTH];
    char* arguments[MAX_NUM_COMMANDS];

    print_welcome(); // Show welcome message

    while (1) {
        read_command(command); // Read command from user
        if (strlen(command) == 0) {
            continue; // If command is empty, prompt again
        }

        if (strcmp(command, "exit") == 0) {
            execute_builtin_command(arguments); // Handle exit command
        } else {
            int arg_count = tokenize_command(command, arguments); // Tokenize command
            if (arg_count > 0) {
                execute_external_command(arguments); // Execute external command
            }
        }
    }

    return 0; // Successful termination
}