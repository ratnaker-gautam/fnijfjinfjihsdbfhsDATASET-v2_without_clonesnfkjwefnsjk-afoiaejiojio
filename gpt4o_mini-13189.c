//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 100
#define SHAPES_COUNT 10

void shape_sending_process(int write_fd) {
    const char *shapes[3] = {"Circle", "Square", "Triangle"};
    
    for (int i = 0; i < SHAPES_COUNT; i++) {
        const char *shape = shapes[i % 3]; // Cycle through shapes
        write(write_fd, shape, strlen(shape) + 1); // Send shape through pipe
        printf("Parent: Sent shape: %s\n", shape);
        sleep(1); // Sleep to simulate some delay in sending shapes
    }

    close(write_fd); // Close write end of the pipe
}

void shape_receiving_process(int read_fd) {
    char buffer[BUFFER_SIZE];
    int counts[3] = {0, 0, 0}; // Initialize counts for Circle, Square, Triangle
    const char *shape_names[3] = {"Circle", "Square", "Triangle"};

    while (read(read_fd, buffer, BUFFER_SIZE) > 0) {
        printf("Child: Received shape: %s\n", buffer);
        
        // Increment the corresponding count for the received shape
        for (int j = 0; j < 3; j++) {
            if (strcmp(buffer, shape_names[j]) == 0) {
                counts[j]++;
            }
        }
    }

    // After reading all shapes, print the counts
    printf("Child: Shape counts:\n");
    for (int k = 0; k < 3; k++) {
        printf("  %s: %d\n", shape_names[k], counts[k]);
    }

    close(read_fd); // Close read end of the pipe
}

int main() {
    int pipe_fd[2]; // Array to hold the pipe file descriptors

    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork(); // Create a child process

    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process
        close(pipe_fd[1]); // Close the writing end
        shape_receiving_process(pipe_fd[0]); // Call function to receive shapes
    } else {
        // Parent process
        close(pipe_fd[0]); // Close the reading end
        shape_sending_process(pipe_fd[1]); // Call function to send shapes
        wait(NULL); // Wait for child process to finish
    }

    return 0; // Successful execution
}