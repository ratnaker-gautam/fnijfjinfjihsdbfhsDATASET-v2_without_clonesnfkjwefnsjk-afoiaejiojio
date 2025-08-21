//Gemma-7B DATASET v1.0 Category: System administration ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LEN 256

int main()
{
    char cmd[MAX_CMD_LEN];
    int i, pid;
    FILE *fp;

    // Create a pipe for communication between parent and child
    int pipefd[2];
    pipe(pipefd);

    // Fork the child process
    pid = fork();

    if (pid == 0)
    {
        // Child process: Read the command from the parent
        read(pipefd[0], cmd, MAX_CMD_LEN);

        // Execute the command
        system(cmd);

        // Exit the child process
        exit(0);
    }
    else
    {
        // Parent process: Write the command to the pipe
        write(pipefd[1], cmd, MAX_CMD_LEN);

        // Listen for the child process to complete
        wait(NULL);

        // Close the pipe
        close(pipefd[0]);
        close(pipefd[1]);

        // Open a file for logging
        fp = fopen("system_log.txt", "a");

        // Write the command and its output to the log file
        fprintf(fp, "Command: %s\n", cmd);
        fprintf(fp, "Output: \n");
        system(cmd);
        fprintf(fp, "\n");

        // Close the file
        fclose(fp);
    }

    return 0;
}