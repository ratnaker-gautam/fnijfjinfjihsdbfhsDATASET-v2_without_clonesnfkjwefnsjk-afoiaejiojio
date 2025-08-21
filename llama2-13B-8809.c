//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

void *create_pipe(void)
{
    int fds[2];
    pipe(fds);
    return mmap(NULL, BUFFER_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fds[0], 0);
}

void send_message(int fd, char *message)
{
    write(fd, message, strlen(message));
}

char *receive_message(int fd)
{
    char buffer[BUFFER_SIZE];
    read(fd, buffer, BUFFER_SIZE);
    return buffer;
}

int main(void)
{
    int fd[2];
    pipe(fd);

    // Create a new process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process
        char *message = "Hello from child process!";
        send_message(fd[1], message);
        exit(EXIT_SUCCESS);
    } else {
        // Parent process
        close(fd[0]);
        char *message = receive_message(fd[1]);
        printf("Received message from child process: %s\n", message);
        wait(NULL);
    }

    return 0;
}