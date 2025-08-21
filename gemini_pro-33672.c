//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

// Custom shell commands
#define SHELL_EXIT "exit"
#define SHELL_CD "cd"

// Custom shell functions
int shell_execute(char *cmd) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        // Child process
        execlp("/bin/sh", "sh", "-c", cmd, NULL);
        perror("execlp");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
        return status;
    }
}

int shell_cd(char *path) {
    return chdir(path);
}

int main() {
    // Custom shell loop
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    while ((nread = getline(&line, &len, stdin)) != -1) {
        // Parse command
        char *cmd = strtok(line, " \n");
        if (cmd == NULL) {
            continue;
        }

        // Execute command
        int status;
        if (strcmp(cmd, SHELL_EXIT) == 0) {
            // Exit shell
            exit(0);
        } else if (strcmp(cmd, SHELL_CD) == 0) {
            // Change directory
            char *path = strtok(NULL, " \n");
            status = shell_cd(path);
        } else {
            // Execute external command
            status = shell_execute(line);
        }

        // Print exit status
        if (status != 0) {
            printf("Command exited with status %d\n", status);
        }
    }

    free(line);
    return 0;
}