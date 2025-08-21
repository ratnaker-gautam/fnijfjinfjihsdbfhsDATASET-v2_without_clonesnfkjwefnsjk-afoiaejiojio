//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 1024
#define TRUE 1
#define FALSE 0

typedef struct {
    char buffer[BUF_SIZE];
    int start;
    int end;
    int count;
} buffer_t;

int main() {
    int fd[2];
    pid_t pid;
    char *message = "Hello, world!";
    int n = strlen(message);
    buffer_t buffer;

    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process writes to pipe
        close(fd[0]);
        write(fd[1], message, n);
        close(fd[1]);
        exit(0);
    } else {
        // Parent process reads from pipe
        close(fd[1]);
        buffer.start = 0;
        buffer.end = 0;
        buffer.count = 0;

        while (TRUE) {
            int bytes_read;

            if (buffer.count == BUF_SIZE) {
                printf("Buffer overflow\n");
                exit(1);
            }

            bytes_read = read(fd[0], buffer.buffer + buffer.end, BUF_SIZE - buffer.end);

            if (bytes_read == -1) {
                if (errno == EINTR) {
                    continue;
                } else {
                    perror("read");
                    exit(1);
                }
            } else if (bytes_read == 0) {
                printf("End of file\n");
                exit(0);
            }

            buffer.end += bytes_read;
            buffer.count += bytes_read;

            if (buffer.count > 0 && buffer.buffer[buffer.start] == '\n') {
                buffer.buffer[--buffer.end] = '\0';
                printf("%s", buffer.buffer + buffer.start);
                buffer.start = buffer.end + 1;
                buffer.end = buffer.start;
                buffer.count = 0;
            }
        }
    }

    return 0;
}