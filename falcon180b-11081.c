//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define MAX_SIZE 1024

int main() {
    int fd1[2];
    int fd2[2];

    if (pipe(fd1) == -1 || pipe(fd2) == -1) {
        printf("Pipe failed\n");
        return 1;
    }

    int pid = fork();

    if (pid == -1) {
        printf("Fork failed\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        close(fd1[0]);
        close(fd2[1]);

        char buffer[MAX_SIZE];
        int bytes_read = read(fd1[0], buffer, MAX_SIZE);

        if (bytes_read <= 0) {
            printf("No data received\n");
            return 1;
        }

        buffer[bytes_read] = '\0';
        printf("Received data: %s\n", buffer);

        char response[MAX_SIZE];
        strcpy(response, "Received data: ");
        strcat(response, buffer);

        write(fd2[0], response, strlen(response));

        close(fd1[1]);
        close(fd2[0]);

        return 0;
    } else {
        // Parent process
        close(fd1[1]);
        close(fd2[0]);

        char message[MAX_SIZE] = "Hello, world!";
        write(fd1[0], message, strlen(message));

        char buffer[MAX_SIZE];
        int bytes_read = read(fd2[0], buffer, MAX_SIZE);

        if (bytes_read <= 0) {
            printf("No data received\n");
            return 1;
        }

        buffer[bytes_read] = '\0';
        printf("Received data: %s\n", buffer);

        close(fd1[0]);
        close(fd2[1]);

        return 0;
    }
}