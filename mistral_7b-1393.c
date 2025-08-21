//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define PIPE_NAME "myfifo"

void sender(char *message) {
    int fd;
    mkfifo(PIPE_NAME, 0666);
    fd = open(PIPE_NAME, O_WRONLY);

    write(fd, message, strlen(message) + 1);
    printf("Sender: Sent message: %s\n", message);
    close(fd);
    remove(PIPE_NAME);
}

void receiver() {
    int fd, status, pid;
    char message[100];

    mkfifo(PIPE_NAME, 0666);
    fd = open(PIPE_NAME, O_RDONLY);

    printf("Receiver: Reading message...\n");
    read(fd, message, sizeof(message));
    printf("Receiver: Received message: %s\n", message);

    close(fd);
    remove(PIPE_NAME);

    pid = fork();
    if (pid > 0) {
        printf("Receiver: Child process created with PID: %d\n", pid);
        wait(&status);
        printf("Receiver: Child process terminated with status: %d\n", status);
    } else if (pid == 0) {
        printf("Child: Received message: %s\n", message);
        exit(0);
    } else {
        perror("Fork failed");
    }
}

int main() {
    char message[100] = "Hello, I have a peaceful message for you.";
    pid_t pid;

    printf("Main process: Sending message...\n");
    sender(message);

    pid = fork();
    if (pid > 0) {
        printf("Main process: Child process created with PID: %d\n", pid);
        receiver();
    } else {
        receiver();
        exit(0);
    }

    return 0;
}