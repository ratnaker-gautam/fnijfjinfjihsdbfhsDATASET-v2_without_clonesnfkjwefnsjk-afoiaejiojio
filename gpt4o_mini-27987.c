//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 100

void child_process(int read_fd, int write_fd) {
    char buffer[BUFFER_SIZE];
    close(write_fd);  // Close unused write end

    // Read message from parent
    read(read_fd, buffer, BUFFER_SIZE);
    printf("Child received: %s\n", buffer);

    // Prepare response
    char response[] = "Hello, Parent! Acknowledged!";
    write(write_fd, response, strlen(response) + 1); // Send response back

    close(read_fd);  // Close read end after done
    exit(0);         // Exit child
}

void parent_process(int read_fd, int write_fd) {
    char message[] = "Hello, Child! This is Parent.";
    write(write_fd, message, strlen(message) + 1);  // Send message to child

    char buffer[BUFFER_SIZE];
    close(write_fd);  // Close unused write end

    // Read response from child
    read(read_fd, buffer, BUFFER_SIZE);
    printf("Parent received: %s\n", buffer);

    close(read_fd); // Close read end after done
}

int main() {
    pid_t pid;
    int parent_to_child[2];  // Pipe for parent to child
    int child_to_parent[2];  // Pipe for child to parent

    // Create parent to child pipe
    if (pipe(parent_to_child) == -1) {
        perror("Failed to create pipe");
        exit(EXIT_FAILURE);
    }

    // Create child to parent pipe
    if (pipe(child_to_parent) == -1) {
        perror("Failed to create pipe");
        exit(EXIT_FAILURE);
    }

    // Forking a new process
    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // In child process
        close(parent_to_child[1]); // Close unused write end of parent to child
        close(child_to_parent[0]); // Close unused read end of child to parent
        child_process(parent_to_child[0], child_to_parent[1]);
    } else {
        // In parent process
        close(parent_to_child[0]); // Close unused read end of parent to child
        close(child_to_parent[1]); // Close unused write end of child to parent
        parent_process(child_to_parent[0], parent_to_child[1]);

        // Wait for child to finish
        wait(NULL);
        printf("Parent process finished.\n");
    }

    return 0;
}