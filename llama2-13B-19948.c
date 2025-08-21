//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

// Global variables
char *cmd_buf = NULL;
int cmd_buf_len = 0;
int argc = 0;
char **argv = NULL;

// Function to print a message to the user
void print_message(const char *message) {
    printf("%s: %s\n", __FILE__, message);
}

// Function to execute a command and print the output
void execute_command(const char *cmd) {
    print_message("Executing command:");
    printf("%s\n", cmd);
    int status;
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        execvp(cmd, argv);
        print_message("Command execution failed");
        exit(1);
    } else {
        // Parent process
        wait(&status);
        print_message("Command executed successfully");
    }
}

// Function to get user input and execute a command
void user_input(void) {
    print_message("Enter a command:");
    printf("> ");
    fgets(cmd_buf, cmd_buf_len, stdin);
    cmd_buf[strcspn(cmd_buf, "\n")] = 0; // Remove newline character
    argc = parse_command(cmd_buf);
    argv = malloc(argc * sizeof(char *));
    parse_arguments(cmd_buf, argv);
    execute_command(cmd_buf);
}

// Function to parse a command and its arguments
int parse_command(char *cmd) {
    int i = 0;
    char *token;
    while ((token = strtok(cmd, " \t")) != NULL) {
        argv[i] = token;
        i++;
    }
    return i;
}

// Function to parse command arguments
void parse_arguments(char *cmd, char **argv) {
    int i = 0;
    char *token;
    while ((token = strtok(cmd, " \t")) != NULL) {
        argv[i] = token;
        i++;
    }
}

int main(void) {
    // Initialize command buffer and its length
    cmd_buf = malloc(MAX_CMD_LEN);
    cmd_buf_len = MAX_CMD_LEN;

    // Main loop
    while (1) {
        // Print a message to the user
        print_message("Welcome to the system administration console!");

        // Get user input and execute a command
        user_input();

        // Sleep for a bit before executing the next command
        sleep(1);
    }

    return 0;
}