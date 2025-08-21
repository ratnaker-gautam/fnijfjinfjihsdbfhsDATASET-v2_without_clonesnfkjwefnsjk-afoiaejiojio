//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define MAX_SIZE 100
#define BUFFER_SIZE 1024

void read_from_fifo(int fd);
void write_to_fifo(int fd);

int main() {
    int fd = -1, ret;
    char path[MAX_SIZE];

    // Create FIFO
    sprintf(path, "/tmp/myfifo");
    ret = mkfifo(path, 0777);
    if (ret == -1) {
        printf("Error creating FIFO\n");
        exit(1);
    }

    // Open FIFO for reading
    fd = open(path, O_RDONLY);
    if (fd == -1) {
        printf("Error opening FIFO for reading\n");
        exit(1);
    }

    // Fork child process
    int child = fork();
    if (child == -1) {
        printf("Error forking child process\n");
        exit(1);
    } else if (child == 0) {
        // Child process writes to FIFO
        write_to_fifo(fd);
        exit(0);
    } else {
        // Parent process reads from FIFO
        read_from_fifo(fd);
        close(fd);
        wait(NULL);
    }

    return 0;
}

void read_from_fifo(int fd) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        buffer[bytes_read] = '\0';
        printf("Received message: %s\n", buffer);
    }
}

void write_to_fifo(int fd) {
    char message[] = "Hello, world!";
    ssize_t bytes_written = write(fd, message, strlen(message));

    if (bytes_written == -1) {
        printf("Error writing to FIFO\n");
        exit(1);
    }
}