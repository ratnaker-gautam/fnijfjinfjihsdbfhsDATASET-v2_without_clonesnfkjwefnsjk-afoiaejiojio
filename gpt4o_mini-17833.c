//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 128

int main() {
    // Buffers for communication
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Create a pipe
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("Pipe failed");
        exit(EXIT_FAILURE);
    }

    // Fork the process
    pid_t pid = fork();

    if (pid < 0) {
        // Fork failed
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {  // Parent process
        close(pipefd[0]); // Close unused read end of the pipe

        // Sending messages to the child
        for (int i = 0; i < 5; i++) {
            snprintf(buffer, sizeof(buffer), "Message %d from parent!", i + 1);
            write(pipefd[1], buffer, strlen(buffer) + 1); // Send message
            printf("Parent sent: %s\n", buffer);

            sleep(1); // Simulating some processing time
        }

        // Send an exit message
        snprintf(buffer, sizeof(buffer), "exit");
        write(pipefd[1], buffer, strlen(buffer) + 1);
        close(pipefd[1]); // Close write end
        wait(NULL); // Wait for child process
    } 
    else {  // Child process
        close(pipefd[1]); // Close unused write end of the pipe

        while (1) {
            read(pipefd[0], buffer, sizeof(buffer)); // Reading message from parent
            if (strcmp(buffer, "exit") == 0) {
                printf("Child received exit message. Terminating.\n");
                break; // Exit if message is "exit"
            }
            printf("Child received: %s\n", buffer);

            // Sending acknowledgment back to parent
            snprintf(response, sizeof(response), "Acknowledgment: Received \"%s\"", buffer);
            printf("Child sending: %s\n", response);
        }

        close(pipefd[0]); // Close read end
    }

    return 0;
}