//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include <sys/wait.h>

#define FIFO_NAME "myfifo"

void write_to_pipe(char *message) {
    int fd;
    mkfifo(FIFO_NAME, 0666);
    fd = open(FIFO_NAME, O_WRONLY);
    write(fd, message, strlen(message) + 1);
    close(fd);
    remove(FIFO_NAME);
}

void read_from_pipe(char *buffer) {
    int fd;
    fd = open(FIFO_NAME, O_RDONLY);
    read(fd, buffer, 100);
    close(fd);
}

int main() {
    pid_t pid;
    char parent_message[100], child_message[100];

    pid = fork();

    if (pid < 0) {
        perror("Fork Failed");
        exit(1);
    }

    if (pid > 0) { // Parent process
        strcpy(parent_message, "Hello from Parent!");
        write_to_pipe(parent_message);
        wait(NULL);

        read_from_pipe(child_message);
        printf("Received message from child: %s\n", child_message);
    } else { // Child process
        waitpid(getppid(), NULL, 0);
        read_from_pipe(child_message);
        printf("Received message from Parent: %s\n", parent_message);

        strcpy(child_message, "Hello from Child!");
        write_to_pipe(child_message);
        exit(0);
    }

    return 0;
}