//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 256

void survivor_process(int write_fd) {
    char *resources[5] = {
        "Water found in the old well",
        "Canned food stash located near the shopping mall",
        "Radios working, need batteries!",
        "Medical supplies found in the abandoned hospital",
        "A map leading to the safe zone"
    };

    for (int i = 0; i < 5; i++) {
        write(write_fd, resources[i], strlen(resources[i]) + 1);
        sleep(1); // Simulate time taken to gather information
    }

    // Send an empty message to signal the end of resources
    write(write_fd, "", 1);
    close(write_fd); // Close the write end of the pipe
}

void scavenger_process(int read_fd) {
    char buffer[BUFFER_SIZE];

    while (1) {
        ssize_t bytesRead = read(read_fd, buffer, sizeof(buffer));
        if (bytesRead > 0) {
            printf("Scavenger: Received info - %s\n", buffer);
        } else {
            // If nothing read, it means the other side closed the channel
            break;
        }
        sleep(2); // Simulate processing time
    }

    close(read_fd); // Close the read end of the pipe
}

int main() {
    int pipe_fds[2];

    // Create pipe
    if (pipe(pipe_fds) == -1) {
        perror("Unable to create pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        // Parent process: Survivor
        close(pipe_fds[0]); // Close the read end of the pipe
        survivor_process(pipe_fds[1]);
        wait(NULL); // Wait for the child to finish
    } else {
        // Child process: Scavenger
        close(pipe_fds[1]); // Close the write end of the pipe
        scavenger_process(pipe_fds[0]);
    }

    printf("=== End of communication ===\n");
    return 0;
}