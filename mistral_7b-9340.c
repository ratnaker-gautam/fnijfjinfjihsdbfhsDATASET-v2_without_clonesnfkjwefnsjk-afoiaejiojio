//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PIPE_NAME "myfifo"

void sender(const char *data) {
    int fd;

    mkfifo(PIPE_NAME, 0666);
    fd = open(PIPE_NAME, O_WRONLY);
    write(fd, data, strlen(data) + 1);
    close(fd);
    remove(PIPE_NAME);
}

void receiver() {
    int fd, status;
    char buffer[1024];
    pid_t pid;

    mkfifo(PIPE_NAME, 0666);
    fd = open(PIPE_NAME, O_RDONLY);

    pid = fork();

    if (pid == 0) { // Child process
        close(fd);
        execlp("/bin/cat", "cat", NULL);
    } else { // Parent process
        wait(&status);

        read(fd, buffer, 1024);
        printf("Received data: %s\n", buffer);
        close(fd);
        remove(PIPE_NAME);
    }
}

int main() {
    const char *data = "Hello from sender!";

    printf("Sender: Writing data to pipe...\n");
    sender(data);

    printf("Receiver: Reading data from pipe...\n");
    receiver();

    return 0;
}