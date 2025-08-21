//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define FIFO_NAME_READ "pipe_read"
#define FIFO_NAME_WRITE "pipe_write"

int main() {
    int fd_write, fd_read;
    pid_t pid;
    char buffer[100];
    char write_message[] = "Hello from Writer!";
    char read_message[100];

    // Create named pipes
    mkfifo(FIFO_NAME_READ, 0666);
    mkfifo(FIFO_NAME_WRITE, 0666);

    // Writer process
    pid = fork();

    if (pid > 0) { // Parent process
        printf("Parent process created writer process\n");
        fd_write = open(FIFO_NAME_WRITE, O_WRONLY);
        write(fd_write, write_message, strlen(write_message) + 1);
        close(fd_write);
        printf("Writer process created and message sent\n");
        unlink(FIFO_NAME_READ);
        unlink(FIFO_NAME_WRITE);
        exit(0);
    } else if (pid == 0) { // Writer process
        printf("Writer process started\n");
        fd_write = open(FIFO_NAME_WRITE, O_WRONLY);
        close(fd_write);
        exit(0);
    }

    // Reader process
    pid = fork();

    if (pid > 0) { // Parent process
        printf("Parent process created reader process\n");
        fd_read = open(FIFO_NAME_READ, O_RDONLY);
        read(fd_read, read_message, sizeof(read_message));
        printf("Message received: %s\n", read_message);
        close(fd_read);
        unlink(FIFO_NAME_READ);
        unlink(FIFO_NAME_WRITE);
        exit(0);
    } else { // Reader process
        printf("Reader process started\n");
        fd_read = open(FIFO_NAME_READ, O_RDONLY);
        close(fd_read);
        exit(0);
    }

    return 0;
}