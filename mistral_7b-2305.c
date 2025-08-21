//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int fd[2], i, len;
    pid_t Pid2;
    char buffer[1024];

    // Create a pipe
    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    // Fork a child process (Pid2)
    Pid2 = fork();

    if (Pid2 < 0) { // Error occurred
        perror("fork failed");
        exit(EXIT_FAILURE);
    } else if (Pid2 > 0) { // Parent process (Pid1)
        close(fd[0]); // Close reading end
        write(fd[1], "Hello from Pid1!", 13); // Write to pipe
        close(fd[1]); // Close writing end

        wait(NULL); // Wait for child process to terminate

        printf("Received message: %s\n", buffer); // Print received message
        exit(EXIT_SUCCESS);

    } else { // Child process (Pid2)
        close(fd[1]); // Close writing end
        len = read(fd[0], buffer, sizeof(buffer)); // Read from pipe
        close(fd[0]); // Close reading end

        printf("Received message: %s\n", buffer); // Print received message
        exit(EXIT_SUCCESS);
    }

    for (i = 0; i < 10; i++) { // Just for fun, print some numbers
        printf("%d\n", i);
        sleep(1);
    }

    return 0;
}

// Just in case, add this at the end to free allocated memory
// But in this case, no memory was allocated
// void free(void *ptr) {}