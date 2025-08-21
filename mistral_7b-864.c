//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

#define PIPE_NAME "myfifo"

void writer(char *message) {
    int fd;
    char buf[100];

    mkfifo(PIPE_NAME, 0666); // Create a named pipe if it doesn't exist

    fd = open(PIPE_NAME, O_WRONLY); // Open the named pipe for writing

    if (fd < 0) {
        perror("Error opening pipe");
        exit(EXIT_FAILURE);
    }

    strcpy(buf, message); // Copy the message to the buffer

    write(fd, buf, strlen(buf) + 1); // Write the message to the named pipe

    printf("Message '%s' sent to the pipe\n", message);

    close(fd); // Close the named pipe

    remove(PIPE_NAME); // Remove the named pipe after use
}

void reader() {
    int fd, len;
    char buf[100];

    fd = open(PIPE_NAME, O_RDONLY); // Open the named pipe for reading

    if (fd < 0) {
        perror("Error opening pipe");
        exit(EXIT_FAILURE);
    }

    while ((len = read(fd, buf, sizeof(buf) - 1)) > 0) { // Read data from the named pipe
        buf[len] = '\0'; // Null-terminate the buffer
        printf("Message received: '%s'\n", buf);
    }

    close(fd); // Close the named pipe

    remove(PIPE_NAME); // Remove the named pipe after use
}

int main() {
    pid_t pid;
    char message[100] = "Hello, I am a message!";

    pid = fork(); // Create a new process

    if (pid < 0) { // Error occurred
        perror("Error forking process");
        exit(EXIT_FAILURE);
    } else if (pid > 0) { // Parent process
        writer(message);
    } else { // Child process
        reader();
    }

    return 0;
}