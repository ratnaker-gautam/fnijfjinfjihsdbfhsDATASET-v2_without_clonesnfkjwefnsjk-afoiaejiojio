//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: mind-bending
// Example of a unique C interprocess communication program
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    // Create a named pipe
    int fd = open("my_pipe", O_RDWR | O_CREAT);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    // Fork a child process
    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        return 1;
    } else if (child == 0) {
        // Child process
        close(fd);
        fd = open("my_pipe", O_RDWR);
        if (fd == -1) {
            perror("open");
            return 1;
        }

        // Read from the pipe
        char buffer[100];
        read(fd, buffer, 100);
        printf("Child received message: %s\n", buffer);
    } else {
        // Parent process
        close(fd);
        fd = open("my_pipe", O_WRONLY);
        if (fd == -1) {
            perror("open");
            return 1;
        }

        // Write to the pipe
        char buffer[100];
        strcpy(buffer, "Hello, world!");
        write(fd, buffer, strlen(buffer));

        // Wait for the child to exit
        wait(NULL);
    }

    return 0;
}