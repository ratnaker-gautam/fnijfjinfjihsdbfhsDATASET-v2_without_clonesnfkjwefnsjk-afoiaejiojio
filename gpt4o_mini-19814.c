//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 256

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int pipe1[2]; // Parent to Child
    int pipe2[2]; // Child to Parent

    // Create the pipes
    if (pipe(pipe1) == -1) {
        handle_error("pipe1");
    }
    if (pipe(pipe2) == -1) {
        handle_error("pipe2");
    }

    pid_t pid = fork();
    if (pid < 0) {
        handle_error("fork");
    }

    if (pid > 0) { // Parent process
        close(pipe1[0]); // Close unused read end of pipe1
        close(pipe2[0]); // Close unused read end of pipe2
        
        char message[BUFFER_SIZE];
        
        printf("Parent: Please enter a message to send to the child (type 'exit' to quit):\n");
        while (1) {
            printf("You: ");
            fgets(message, BUFFER_SIZE, stdin);
            message[strcspn(message, "\n")] = 0; // Remove newline character

            write(pipe1[1], message, strlen(message) + 1); // Send message to child
            
            if (strcmp(message, "exit") == 0) {
                break; // Exit the loop if the parent types 'exit'
            }

            // Read message from child
            char reply[BUFFER_SIZE];
            read(pipe2[0], reply, BUFFER_SIZE);
            printf("Child: %s\n", reply);
        }

        close(pipe1[1]); // Close write end of pipe1
        close(pipe2[0]); // Close read end of pipe2
    } else { // Child process
        close(pipe1[1]); // Close unused write end of pipe1
        close(pipe2[0]); // Close unused read end of pipe2
        
        char received[BUFFER_SIZE];
        
        while (1) {
            // Read message from parent
            read(pipe1[0], received, BUFFER_SIZE);
            printf("Child received: %s\n", received);

            if (strcmp(received, "exit") == 0) {
                break; // Exit the loop if the parent sent 'exit'
            }
            
            // Prepare a reply
            char reply[BUFFER_SIZE];
            snprintf(reply, sizeof(reply), "Message '%s' received.", received);
            write(pipe2[1], reply, strlen(reply) + 1); // Send reply back to parent
        }

        close(pipe1[0]); // Close read end of pipe1
        close(pipe2[1]); // Close write end of pipe2
    }

    return 0;
}