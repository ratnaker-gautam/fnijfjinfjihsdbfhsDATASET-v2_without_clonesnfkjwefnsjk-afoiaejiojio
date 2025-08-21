//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>

#define PIPE_NAME "parent_child_pipe"

int main() {
    int parent_fd[2], child_fd[2];
    pid_t child_pid;
    char random_data[100];
    int i;

    // Create a named pipe for interprocess communication
    if (pipe(parent_fd) < 0 || pipe(child_fd) < 0) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    child_pid = fork();

    if (child_pid < 0) {
        perror("Error forking process");
        exit(EXIT_FAILURE);
    } else if (child_pid > 0) { // Parent process

        close(child_fd[0]); // Close read end of pipe in parent process
        close(parent_fd[1]); // Close write end of pipe in parent process

        // Generate random data
        srand(time(NULL));
        for (i = 0; i < 10; i++) {
            sprintf(random_data + i * 10, "%d", rand() % 100);
        }

        // Write random data to named pipe
        if (write(parent_fd[1], random_data, strlen(random_data)) < 0) {
            perror("Error writing to pipe");
            exit(EXIT_FAILURE);
        }

        close(parent_fd[1]); // Close write end of pipe in parent process
        wait(NULL); // Wait for child process to finish

        printf("Parent process: Random data written to pipe and child process finished.\n");

    } else { // Child process

        close(parent_fd[1]); // Close write end of pipe in child process
        close(child_fd[0]); // Close read end of pipe in child process (but not before reading data)

        // Read random data from named pipe
        int data_len = read(child_fd[1], random_data, sizeof(random_data));
        random_data[data_len] = '\0'; // Null-terminate string

        // Perform calculations on the random data
        int sum = 0;
        for (int i = 0; random_data[i] != '\0'; i++) {
            sum += atoi(&random_data[i]);
        }

        printf("Child process: Sum of random data received from pipe is %d.\n", sum);

        close(child_fd[1]); // Close read end of pipe in child process
        exit(EXIT_SUCCESS);
    }

    return EXIT_SUCCESS;
}