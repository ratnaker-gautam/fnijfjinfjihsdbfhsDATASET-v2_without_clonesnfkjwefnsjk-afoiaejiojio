//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#define FIFO_NAME "myfifo"

void producer(int fd) {
    char str[10] = "Hello";
    write(fd, str, strlen(str) + 1);
    printf("Produced: %s\n", str);
}

void consumer(int fd) {
    char buffer[11];
    ssize_t n;
    while ((n = read(fd, buffer, sizeof(buffer))) > 0) {
        printf("Consumed: %s\n", buffer);
        memset(buffer, 0, sizeof(buffer));
    }
    if (n < 0) {
        perror("Error reading from pipe");
        exit(EXIT_FAILURE);
    }
}

int main() {
    int pd[2], cd[2];
    pid_t pid;

    if (pipe(pd) < 0 || pipe(cd) < 0) {
        perror("Pipe failed");
        exit(EXIT_FAILURE);
    }

    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process (consumer)
        close(pd[0]);
        close(pd[1]);
        close(cd[0]);
        consumer(cd[1]);
        close(cd[1]);
    } else { // Child process (producer)
        close(cd[0]);
        close(cd[1]);
        producer(pd[1]);
        close(pd[0]);
        close(pd[1]);
        exit(EXIT_SUCCESS);
    }

    unlink(FIFO_NAME);
    return 0;
}