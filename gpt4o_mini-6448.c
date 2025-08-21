//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_NAME "my_fifo"
#define BUFFER_SIZE 100

void create_fifo() {
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo error");
        exit(EXIT_FAILURE);
    }
}

void writer_process() {
    int fd;
    char message[BUFFER_SIZE];

    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("open error");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Writer: Enter a message (type 'exit' to quit): ");
        fgets(message, BUFFER_SIZE, stdin);

        // Remove newline character from input
        message[strcspn(message, "\n")] = 0;

        if (strcmp(message, "exit") == 0) {
            break;
        }

        write(fd, message, strlen(message) + 1); // Sending message
        printf("Writer: Sent \"%s\"\n", message);
    }

    close(fd);
}

void reader_process() {
    int fd;
    char message[BUFFER_SIZE];

    fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("open error");
        exit(EXIT_FAILURE);
    }

    while (1) {
        read(fd, message, BUFFER_SIZE);
        if (strcmp(message, "exit") == 0) {
            printf("Reader: Exiting...\n");
            break;
        }
        printf("Reader: Received \"%s\"\n", message);
    }

    close(fd);
}

int main() {
    pid_t pid;

    create_fifo(); // Creating the FIFO

    pid = fork(); // Fork to create a new process

    if (pid < 0) {
        perror("fork error");
        exit(EXIT_FAILURE);
    }

    // Child process
    if (pid == 0) {
        reader_process();
        exit(EXIT_SUCCESS);
    } 
    // Parent process
    else {
        writer_process();
        // Optionally could wait for child process to finish
        wait(NULL);
        // Clean up the FIFO
        unlink(FIFO_NAME);
    }

    return 0;
}