//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

/*
 * A simple C program that demonstrates some basic system administration tasks,
 * such as creating and managing processes, accessing files, and managing memory.
 */

int main(int argc, char *argv[]) {
    // Create a child process.
    pid_t child_pid = fork();
    if (child_pid == 0) {
        // This is the child process.
        // Open a file and write some data to it.
        FILE *fp = fopen("test.txt", "w");
        if (fp == NULL) {
            perror("fopen");
            exit(EXIT_FAILURE);
        }
        fprintf(fp, "Hello, world!\n");
        fclose(fp);

        // Allocate some memory.
        char *buf = malloc(1024);
        if (buf == NULL) {
            perror("malloc");
            exit(EXIT_FAILURE);
        }
        memset(buf, 0, 1024);

        // Copy some data into the buffer.
        strcpy(buf, "Hello, world!\n");

        // Print the data in the buffer.
        printf("%s", buf);

        // Free the memory.
        free(buf);

        // Exit the child process.
        exit(EXIT_SUCCESS);
    } else if (child_pid > 0) {
        // This is the parent process.
        // Wait for the child process to exit.
        int status;
        waitpid(child_pid, &status, 0);

        // Check the exit status of the child process.
        if (WIFEXITED(status)) {
            // The child process exited normally.
            int exit_status = WEXITSTATUS(status);
            printf("Child process exited with status %d\n", exit_status);
        } else if (WIFSIGNALED(status)) {
            // The child process was terminated by a signal.
            int signal_number = WTERMSIG(status);
            printf("Child process was terminated by signal %d\n", signal_number);
        } else {
            // The child process exited abnormally.
            printf("Child process exited abnormally\n");
        }
    } else {
        // The fork() call failed.
        perror("fork");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}