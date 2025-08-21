//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define FIFO_NAME "happy_pipe"

void create_fifo(void);
void write_happy_message(int fd_write);
void read_happy_message(int fd_read);

int main() {
    int fd_read, fd_write;
    pid_t pid;

    create_fifo();

    pid = fork();

    if (pid > 0) { // Parent process
        printf("Parent: I'm creating a happy pipe and writing a message!\n");
        fd_write = open(FIFO_NAME, O_WRONLY);
        write_happy_message(fd_write);
        close(fd_write);
        printf("Parent: I've written a happy message, waiting for the child to read it!\n");
        wait(NULL);
        printf("Parent: The child has read the message, exiting...\n");
        exit(0);
    } else if (pid == 0) { // Child process
        printf("Child: I'm reading a happy message from my parent!\n");
        fd_read = open(FIFO_NAME, O_RDONLY);
        read_happy_message(fd_read);
        close(fd_read);
        printf("Child: I've read a happy message from my parent, exiting...\n");
        exit(0);
    } else { // Error handling for fork()
        perror("Error: fork()");
        exit(EXIT_FAILURE);
    }

    return 0;
}

void create_fifo() {
    int fd;

    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("Error: mkfifo()");
        exit(EXIT_FAILURE);
    }

    printf("HappyIPC: Creating FIFO \"%s\"...\n", FIFO_NAME);
}

void write_happy_message(int fd_write) {
    const char *message = "Hello, I'm sending you a happy message! :)\n";

    printf("Writing to FIFO: %s\n", message);
    write(fd_write, message, strlen(message) + 1);
}

void read_happy_message(int fd_read) {
    char buffer[1024];
    ssize_t bytes_read;

    printf("Reading from FIFO: \n");
    bytes_read = read(fd_read, buffer, sizeof(buffer) - 1);

    if (bytes_read > 0) {
        buffer[bytes_read] = '\0';
        printf("Received message: %s\n", buffer);
    } else {
        perror("Error: read()");
    }
}