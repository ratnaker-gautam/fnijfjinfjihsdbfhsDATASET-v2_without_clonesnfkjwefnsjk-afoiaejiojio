//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 20

// Function to execute a command
void execute_command(char *command) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == 0) {
        // Child process
        execlp(command, command, NULL);
        exit(1);
    } else if (pid < 0) {
        perror("fork");
        exit(1);
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }
}

// Function to detect intrusion
void detect_intrusion(int signal) {
    printf("Intrusion detected!\n");
}

// Main function
int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;
    char *arguments[MAX_ARGUMENTS];
    int num_arguments;

    // Set up signal handler
    signal(SIGINT, detect_intrusion);

    // Main loop
    while (1) {
        // Prompt user for input
        printf("Enter command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Parse input
        command = strtok(input_buffer, " ");
        num_arguments = 0;
        while (command!= NULL && num_arguments < MAX_ARGUMENTS) {
            arguments[num_arguments] = command;
            num_arguments++;
            command = strtok(NULL, " ");
        }

        // Execute command
        execute_command(command);
    }

    return 0;
}