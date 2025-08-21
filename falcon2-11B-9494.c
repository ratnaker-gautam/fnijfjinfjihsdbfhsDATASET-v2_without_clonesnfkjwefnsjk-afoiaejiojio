//Falcon2-11B DATASET v1.0 Category: CPU usage monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define PIPE_SIZE 1024

int main(int argc, char **argv) {
    int fd[2];
    pid_t pid;
    int cpu[PIPE_SIZE];

    // Create a pipe for communication between child and parent processes
    if (pipe(fd) == -1) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    if ((pid = fork()) == -1) {
        perror("Error forking child process");
        exit(EXIT_FAILURE);
    }

    // Close the read end of the pipe in the child process
    if (pid == 0) {
        close(fd[0]);
    }

    // Wait for the parent process to exit
    if (pid > 0) {
        waitpid(pid, NULL, 0);
    }

    // Close the write end of the pipe in the parent process
    close(fd[1]);

    // Set the process group ID of the parent process
    if (setpgid(0, 0) == -1) {
        perror("Error setting process group ID");
        exit(EXIT_FAILURE);
    }

    // Duplicate the file descriptor of the read end of the pipe to STDOUT
    if (dup2(fd[0], STDOUT_FILENO) == -1) {
        perror("Error duplicating file descriptor");
        exit(EXIT_FAILURE);
    }

    // Execute the 'top' command with the '-b' option and the path to the pipe file as an argument
    execlp("top", "top", "-b", "/dev/fd/0", (char *) NULL);

    // Print success message if the program executes without errors
    printf("CPU usage monitor program executed successfully!\n");

    return 0;
}