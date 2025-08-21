//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define FILE_NAME "sample.txt"
#define BUFFER_SIZE 256

typedef struct {
    int fd;
    char buffer[BUFFER_SIZE];
} file_handler;

file_handler open_file(const char *filename, const char *mode) {
    file_handler handler;
    handler.fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (handler.fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    if (mode[0] == 'w') {
        ftruncate(handler.fd, 0);
    }

    return handler;
}

void close_file(file_handler *handler) {
    close(handler->fd);
}

size_t read_file(file_handler *handler, char *buffer, size_t size) {
    return read(handler->fd, buffer, size);
}

size_t write_file(file_handler *handler, const char *buffer, size_t size) {
    return write(handler->fd, buffer, size);
}

void print_file_content(file_handler handler) {
    ssize_t bytes_read;
    while ((bytes_read = read(handler.fd, handler.buffer, BUFFER_SIZE)) > 0) {
        fwrite(handler.buffer, bytes_read, 1, stdout);
    }
}

int main() {
    file_handler file_handler = open_file(FILE_NAME, "w");
    char *message = "Hello World!";
    write_file(&file_handler, message, strlen(message) + 1);

    printf("Content of the file:\n");
    print_file_content(file_handler);

    close_file(&file_handler);

    return EXIT_SUCCESS;
}