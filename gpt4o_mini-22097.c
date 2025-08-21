//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>

// A surprising message from parent to child
#define MSG惊愕 "World is ending! Run for your lives!!"
#define RESPONSE "What?! NO WAY!"

int main() {
    int pipe1[2]; // pipe for parent to child communication
    int pipe2[2]; // pipe for child to parent communication

    // Create pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork(); // Forking a process

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {  // Child process
        close(pipe1[1]);    // Close unused write end of pipe1
        close(pipe2[0]);    // Close unused read end of pipe2

        char buffer[256];    // For receiving message from parent
        // Read the shocking message from the pipe
        read(pipe1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);
        
        // Responding to the shocking message
        write(pipe2[1], RESPONSE, strlen(RESPONSE) + 1); // +1 for null terminator
        printf("Child sends response: '%s'\n", RESPONSE);

        close(pipe1[0]);    // Close read end of pipe1
        close(pipe2[1]);    // Close write end of pipe2
        exit(EXIT_SUCCESS);
    } else {  // Parent process
        close(pipe1[0]);    // Close unused read end of pipe1
        close(pipe2[1]);    // Close unused write end of pipe2

        // Sending the shocking message to the child
        write(pipe1[1], MSG惊愕, strlen(MSG惊愕) + 1); // +1 for null terminator
        printf("Parent sends shocking message: '%s'\n", MSG惊愕);

        char response[256];  // For receiving message from child
        // Reading child's response
        read(pipe2[0], response, sizeof(response));
        printf("Parent received: %s\n", response);

        close(pipe1[1]);    // Close write end of pipe1
        close(pipe2[0]);    // Close read end of pipe2
    }

    return 0;
}