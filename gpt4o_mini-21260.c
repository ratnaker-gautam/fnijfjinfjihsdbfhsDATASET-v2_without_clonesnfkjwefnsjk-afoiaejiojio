//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 128  // Define the size of our communication buffer

int main() {
    int pipefd[2];  // File descriptors for the pipe
    pid_t cpid;     // Process ID for the child
    char buf[BUFFER_SIZE];  // Buffer for reading data from the pipe
    const char *message = "Hello from the parent process!\n";

    // Creating a pipe; the pipefd array will contain the read and write file descriptors
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Forking a child process
    cpid = fork();
    if (cpid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (cpid == 0) {    // Child process
        close(pipefd[1]);  // Close unused write end

        // Reading a message from the pipe
        read(pipefd[0], buf, BUFFER_SIZE);
        printf("Child received: %s", buf);  // Display the message received

        // Sending a response back to the parent process
        const char *response = "Hello from the child process!\n";
        write(pipefd[0], response, strlen(response) + 1);  // Send response to parent

        close(pipefd[0]);  // Close the read end
        _exit(EXIT_SUCCESS); // Exit gracefully
    } else {            // Parent process
        close(pipefd[0]);  // Close unused read end

        // Sending a message to the child
        write(pipefd[1], message, strlen(message) + 1);  // Ensure null-termination

        // Waiting for the child process to finish
        wait(NULL);
        
        // Reading the child's response from the pipe
        read(pipefd[1], buf, BUFFER_SIZE);
        printf("Parent received: %s", buf);  // Display the message received

        close(pipefd[1]);  // Close the write end
    }

    return EXIT_SUCCESS;  // Indicate successful completion of the program
}