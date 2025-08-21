//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int my_pipe[2]; // A magical pipe for communication!
    int return_status; // Let's keep track of the status

    // Create the pipe, opening a channel of communication!
    if (pipe(my_pipe) == -1) {
        perror("Pipe creation failed! Alas, our plans are thwarted!");
        exit(EXIT_FAILURE);
    }

    // Now, let's create a child process, our little helper!
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("Fork failed! Our hopes are dashed!");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0) { // We are in the child process now!
        // Time to send a message to our parent!
        char message[] = "Hey there, parent! Process communication rocks!";
        if (write(my_pipe[1], message, sizeof(message)) == -1) {
            perror("Sending message failed! Our words are lost in the void!");
            exit(EXIT_FAILURE);
        }

        // We've shared our secrets, so let's exit gracefully!
        exit(EXIT_SUCCESS);
    } else { // We are in the parent process, the orchestrator!
        // Let's wait for our child to finish its task!
        if (waitpid(child_pid, &return_status, 0) == -1) {
            perror("Waiting for child failed! Impatience has its consequences!");
            exit(EXIT_FAILURE);
        }

        // The child has spoken! Let's hear its message!
        char buffer[100];
        if (read(my_pipe[0], buffer, sizeof(buffer)) == -1) {
            perror("Reading message failed! Deafness strikes us!");
            exit(EXIT_FAILURE);
        }

        // Triumphant! We have received the message!
        printf("Parent received: %s\n", buffer);
    }

    // We've danced and communicated merrily! Let's clean up our mess!
    close(my_pipe[0]);
    close(my_pipe[1]);

    return EXIT_SUCCESS;
}