//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define FIFO_NAME "chat_fifo"
#define BUFFER_SIZE 256

void create_fifo() {
    if (mkfifo(FIFO_NAME, 0666) != 0) {
        perror("mkfifo error");
        exit(EXIT_FAILURE);
    }
}

void writer_process() {
    int fd;
    char message[BUFFER_SIZE];

    fd = open(FIFO_NAME, O_WRONLY);
    if (fd < 0) {
        perror("open error");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("You: ");
        fgets(message, BUFFER_SIZE, stdin);
        // Remove newline character if exists
        message[strcspn(message, "\n")] = 0;

        if (strcmp(message, "exit") == 0) {
            break;
        }

        write(fd, message, strlen(message) + 1);
    }

    close(fd);
    unlink(FIFO_NAME); // Clean up the FIFO
}

void reader_process() {
    int fd;
    char message[BUFFER_SIZE];

    fd = open(FIFO_NAME, O_RDONLY);
    if (fd < 0) {
        perror("open error");
        exit(EXIT_FAILURE);
    }

    while (1) {
        read(fd, message, BUFFER_SIZE);
        if (strcmp(message, "exit") == 0) {
            break;
        }
        printf("Friend: %s\n", message);
    }

    close(fd);
}

int main() {
    pid_t pid;

    create_fifo();

    pid = fork();
    if (pid < 0) {
        perror("fork error");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process: reader
        reader_process();
    } else {
        // Parent process: writer
        writer_process();
    }

    return 0;
}