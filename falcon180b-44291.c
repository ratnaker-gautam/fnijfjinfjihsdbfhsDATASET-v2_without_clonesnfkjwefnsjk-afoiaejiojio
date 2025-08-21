//Falcon-180B DATASET v1.0 Category: File handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define FILE_NAME "data.txt"
#define NUM_OF_PROCESSES 4

void write_to_file(int fd) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    while ((bytes_read = read(0, buffer, BUFFER_SIZE)) > 0) {
        write(fd, buffer, bytes_read);
    }
    close(fd);
    exit(0);
}

void read_from_file(int fd) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        write(1, buffer, bytes_read);
    }
    close(fd);
    exit(0);
}

int main() {
    int fds[NUM_OF_PROCESSES];
    int i;
    for (i = 0; i < NUM_OF_PROCESSES; i++) {
        if ((fds[i] = open(FILE_NAME, O_WRONLY | O_CREAT, 0666)) == -1) {
            perror("open");
            exit(1);
        }
    }
    for (i = 0; i < NUM_OF_PROCESSES; i++) {
        if (fork() == 0) {
            write_to_file(fds[i]);
        }
    }
    for (i = 0; i < NUM_OF_PROCESSES; i++) {
        if (fork() == 0) {
            read_from_file(fds[i]);
        }
    }
    for (i = 0; i < NUM_OF_PROCESSES; i++) {
        close(fds[i]);
    }
    return 0;
}