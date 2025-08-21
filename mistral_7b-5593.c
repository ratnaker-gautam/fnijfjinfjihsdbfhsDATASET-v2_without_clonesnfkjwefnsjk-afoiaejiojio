//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define PIPE_NAME "my_pipe"

int main(void) {
    int fd_parent_to_child[2];
    int fd_child_to_parent[2];
    pid_t child_pid;
    char buffer[100];

    // Create pair of pipes
    if (pipe(fd_parent_to_child) < 0 || pipe(fd_child_to_parent) < 0) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    // Fork child process
    child_pid = fork();

    if (child_pid < 0) { // Error occurred
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (child_pid > 0) { // Parent process
        close(fd_parent_to_child[0]); // Close read end
        close(fd_child_to_parent[1]); // Close write end

        // Write message to child
        write(fd_child_to_parent[0], "Hello from parent!\n", strlen("Hello from parent!\n"));
        close(fd_child_to_parent[0]);

        // Read response from child
        read(fd_parent_to_child[0], buffer, sizeof(buffer));
        printf("Child responded: %s\n", buffer);

        close(fd_parent_to_child[1]);

        unlink(PIPE_NAME); // Remove pipe after usage
        exit(EXIT_SUCCESS);
    } else { // Child process
        close(fd_parent_to_child[1]); // Close write end
        close(fd_child_to_parent[0]); // Close read end

        // Read message from parent
        read(fd_parent_to_child[0], buffer, sizeof(buffer));
        printf("Received message: %s\n", buffer);

        // Write response back to parent
        write(fd_child_to_parent[1], "Hello from child!\n", strlen("Hello from child!\n"));

        close(fd_parent_to_child[0]);
        close(fd_child_to_parent[1]);

        exit(EXIT_SUCCESS);
    }
}