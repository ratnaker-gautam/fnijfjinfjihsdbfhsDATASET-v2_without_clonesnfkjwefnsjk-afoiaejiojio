//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <string.h>

#define FIFO_NAME "myfifo"

int main() {
    int fd;
    char buf[1024];
    int num_processes = 5;
    int pipes[num_processes][2];

    // Create the FIFO for communication.
    if (mkfifo(FIFO_NAME, 0666) < 0) {
        perror("mkfifo");
        exit(1);
    }

    // Create the pipes for communication between parent and child processes.
    for (int i = 0; i < num_processes; i++) {
        if (pipe(pipes[i]) < 0) {
            perror("pipe");
            exit(1);
        }
    }

    // Fork the child processes.
    for (int i = 0; i < num_processes; i++) {
        pid_t child_pid = fork();
        if (child_pid < 0) {
            perror("fork");
            exit(1);
        } else if (child_pid == 0) {
            // Child process.

            // Close the read end of the pipe.
            close(pipes[i][0]);

            // Write a message to the pipe.
            sprintf(buf, "Hello from child process %d!\n", i);
            write(pipes[i][1], buf, strlen(buf));

            // Close the write end of the pipe.
            close(pipes[i][1]);

            // Exit the child process.
            exit(0);
        }
    }

    // Parent process.

    // Open the FIFO for reading.
    fd = open(FIFO_NAME, O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    // Read messages from the FIFO.
    while (1) {
        memset(buf, 0, sizeof(buf));
        int num_bytes = read(fd, buf, sizeof(buf));
        if (num_bytes < 0) {
            perror("read");
            exit(1);
        } else if (num_bytes == 0) {
            // No more messages to read.
            break;
        } else {
            // Print the message.
            printf("%s", buf);
        }
    }

    // Close the FIFO.
    close(fd);

    // Wait for child processes to exit.
    for (int i = 0; i < num_processes; i++) {
        wait(NULL);
    }

    // Unlink the FIFO.
    unlink(FIFO_NAME);

    return 0;
}