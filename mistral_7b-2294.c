//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: distributed
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_MESSAGE_SIZE 100

void send_message(int sender_pid, char *message) {
    int fd[2];
    pid_t receiver_pid = fork();

    if (receiver_pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (receiver_pid > 0) {
        if (pipe(fd) < 0) {
            perror("Pipe failed");
            exit(EXIT_FAILURE);
        }

        write(fd[1], message, strlen(message) + 1);
        close(fd[0]);
        close(fd[1]);

        wait(NULL);
    } else {
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);

        char received_message[MAX_MESSAGE_SIZE];
        fgets(received_message, MAX_MESSAGE_SIZE, stdin);
        printf("Received message: %s\n", received_message);

        exit(EXIT_SUCCESS);
    }

    sender_pid = receiver_pid;
}

int main() {
    char message1[] = "Hello, I am sender 1!";
    char message2[] = "Hello, I am sender 2!";

    pid_t pid1 = fork();
    pid_t pid2 = fork();

    if (pid1 < 0 || pid2 < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid1 == 0) {
        send_message(pid2, message1);
    } else if (pid2 == 0) {
        send_message(pid1, message2);
    } else {
        wait(NULL);
        wait(NULL);
    }

    return EXIT_SUCCESS;
}