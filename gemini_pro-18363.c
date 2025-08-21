//GEMINI-pro DATASET v1.0 Category: System administration ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

// Function to execute a system command
int execute_command(char *command) {
    pid_t pid;
    int status;

    // Fork a child process
    pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }
    else if (pid == 0) {
        // Child process
        execlp("/bin/sh", "sh", "-c", command, NULL);
        perror("execlp");
        exit(1);
    }
    else {
        // Parent process
        waitpid(pid, &status, 0);
        return status;
    }
}

int main() {
    // Get the hostname
    char hostname[256];
    gethostname(hostname, sizeof(hostname));

    // Print the hostname
    printf("Hostname: %s\n", hostname);

    // Get the current working directory
    char cwd[256];
    getcwd(cwd, sizeof(cwd));

    // Print the current working directory
    printf("Current working directory: %s\n", cwd);

    // Execute a system command
    int status = execute_command("ls -l");

    // Print the status of the command
    printf("Status: %d\n", status);

    return 0;
}