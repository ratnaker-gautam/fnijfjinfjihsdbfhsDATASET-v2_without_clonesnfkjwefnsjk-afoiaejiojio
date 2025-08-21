//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: minimalist
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

#define PIPE_NAME "myfifo"

void producer(void) {
    int fd;
    char str[] = "Hello from Producer!";

    mkfifo(PIPE_NAME, 0666);

    fd = open(PIPE_NAME, O_WRONLY);
    write(fd, str, strlen(str) + 1);
    close(fd);

    printf("Producer: Data sent.\n");
    unlink(PIPE_NAME);
}

void consumer(void) {
    int fd;
    char buffer[100];

    fd = open(PIPE_NAME, O_RDONLY);
    read(fd, buffer, sizeof(buffer));
    printf("Consumer: Received: %s\n", buffer);
    close(fd);

    printf("Consumer: Exiting.\n");
}

int main() {
    pid_t pid;

    pid = fork();

    if (pid < 0) {
        perror("Fork Failed");
        exit(1);
    } else if (pid > 0) {
        producer();
        wait(NULL);
    } else {
        consumer();
    }

    return 0;
}