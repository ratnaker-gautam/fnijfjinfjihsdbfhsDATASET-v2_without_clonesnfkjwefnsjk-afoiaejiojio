//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024

char cmd_buffer[MAX_CMD_LEN];

int main() {
    char *cmd;
    int status;
    pid_t pid;

    // Loop until the user enters "exit"
    while (1) {
        // Print the shell prompt
        printf("$ ");

        // Get the user's command
        cmd = fgets(cmd_buffer, MAX_CMD_LEN, stdin);

        // Check if the user entered "exit"
        if (strcmp(cmd, "exit") == 0) {
            break;
        }

        // Split the command into words
        char *argv[MAX_CMD_LEN];
        char *p = strtok(cmd, " ");
        int i = 0;
        while (p) {
            argv[i++] = p;
            p = strtok(NULL, " ");
        }

        // Create a child process
        pid = fork();

        // If the child process is successful, continue
        if (pid == 0) {
            execvp(argv[0], argv);
            exit(1);
        }

        // Wait for the child process to complete
        wait(&status);

        // Print the output of the child process
        printf("%d\n", status);
    }

    return 0;
}