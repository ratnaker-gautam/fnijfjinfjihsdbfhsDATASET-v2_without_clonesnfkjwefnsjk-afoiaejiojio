//GEMINI-pro DATASET v1.0 Category: System administration ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

// A custom function to simulate a system command
int my_system(const char *command)
{
    // Create a child process
    pid_t pid = fork();

    if (pid == 0) {
        // This is the child process
        // Execute the command using execlp
        execlp("/bin/sh", "sh", "-c", command, NULL);
        // If execlp fails, print an error message and exit
        perror("execlp");
        exit(1);
    } else if (pid > 0) {
        // This is the parent process
        // Wait for the child process to finish
        int status;
        waitpid(pid, &status, 0);
        // Return the exit status of the child process
        return WEXITSTATUS(status);
    } else {
        // fork failed
        perror("fork");
        return -1;
    }
}

int main()
{
    // Set up a loop to simulate a REPL (read-eval-print loop)
    char input[1024];
    while (1) {
        // Print the prompt
        printf("> ");
        // Read the user's input
        fgets(input, sizeof(input), stdin);
        // Remove the newline character from the end of the input
        input[strcspn(input, "\n")] = 0;
        // Check if the user entered "exit"
        if (strcmp(input, "exit") == 0) {
            break;
        }
        // Execute the user's command using my_system
        int status = my_system(input);
        // Print the exit status of the command
        printf("Exit status: %d\n", status);
    }

    return 0;
}