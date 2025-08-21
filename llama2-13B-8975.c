//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define BUFFER_SIZE 1024

int main() {
    int fd[2];
    char buffer[BUFFER_SIZE];
    char *message = "Hello, world!";

    // Create a pipe for communication
    if (pipe(fd) < 0) {
        perror("Pipe creation failed");
        return 1;
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    // In parent process, write to the pipe
    if (pid == 0) {
        write(fd[1], message, strlen(message));
        close(fd[1]);
    } else {
        // In child process, read from the pipe
        read(fd[0], buffer, BUFFER_SIZE);
        close(fd[0]);

        // Print the received message
        printf("Received message: %s\n", buffer);

        // Mmap the received message to a memory region
        char *msg_ptr = mmap(NULL, BUFFER_SIZE, PROT_READ, MAP_PRIVATE, fd, 0);
        if (msg_ptr == MAP_FAILED) {
            perror("Mmap failed");
            return 1;
        }

        // Print the received message again
        printf("Received message (mmapped): %s\n", msg_ptr);

        // Unmap the memory region
        munmap(msg_ptr, BUFFER_SIZE);
    }

    return 0;
}