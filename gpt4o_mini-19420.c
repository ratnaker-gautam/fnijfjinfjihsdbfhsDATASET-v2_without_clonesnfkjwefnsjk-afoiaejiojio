//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 20

// Function to calculate the square of numbers.
void calculate_square(int n, int write_fd) {
    for (int i = 1; i <= n; i++) {
        int square = i * i;
        write(write_fd, &square, sizeof(square));
        printf("Child Process: Calculated square of %d: %d\n", i, square);
    }
}

// Function to read results from the child process.
void read_squares(int read_fd, int n) {
    int result;
    for (int i = 0; i < n; i++) {
        read(read_fd, &result, sizeof(result));
        printf("Parent Process: Received square: %d\n", result);
    }
}

int main() {
    int fd[2];
    
    // Create the pipe
    if (pipe(fd) == -1) {
        perror("Pipe creation failed!");
        exit(EXIT_FAILURE);
    }

    // Create the child process
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed!");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // Child process
        close(fd[0]); // Close reading end in child
        int n = 5; // Number of squares to compute
        printf("Child Process: Starting calculations for squares up to %d...\n", n);
        calculate_square(n, fd[1]);
        close(fd[1]); // Close writing end after use
        exit(EXIT_SUCCESS);
    } else { // Parent process
        close(fd[1]); // Close writing end in parent
        int n = 5;
        printf("Parent Process: Waiting to receive squares...\n");
        read_squares(fd[0], n);
        wait(NULL); // Wait for the child process to finish
        printf("Parent Process: Child has finished. Bye!\n");
        close(fd[0]); // Close reading end after use
    }
    
    return 0;
}