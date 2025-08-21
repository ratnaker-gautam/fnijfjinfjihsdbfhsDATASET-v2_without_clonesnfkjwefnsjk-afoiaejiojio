//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_SIZE 1024

void send_message(int fd) {
    char message[MAX_SIZE];
    printf("Enter message: ");
    fgets(message, MAX_SIZE, stdin);

    write(fd, message, strlen(message));
}

void receive_message(int fd) {
    char message[MAX_SIZE];
    int bytes_received = 0;

    while (bytes_received < MAX_SIZE) {
        bytes_received += read(fd, message + bytes_received, MAX_SIZE - bytes_received);
        if (bytes_received < 0) {
            printf("Error reading message\n");
            exit(1);
        }
    }

    printf("Received message: %s\n", message);
}

int main() {
    int fd1[2], fd2[2];

    if (pipe(fd1) == -1 || pipe(fd2) == -1) {
        printf("Error creating pipes\n");
        exit(1);
    }

    int pid = fork();

    if (pid == -1) {
        printf("Error forking\n");
        exit(1);
    } else if (pid == 0) {
        close(fd1[1]);
        close(fd2[0]);

        send_message(fd2[1]);
        receive_message(fd1[0]);

        close(fd1[0]);
        close(fd2[1]);
        exit(0);
    } else {
        close(fd1[0]);
        close(fd2[1]);

        send_message(fd1[1]);
        receive_message(fd2[0]);

        close(fd1[1]);
        close(fd2[0]);
        wait(NULL);
    }

    return 0;
}