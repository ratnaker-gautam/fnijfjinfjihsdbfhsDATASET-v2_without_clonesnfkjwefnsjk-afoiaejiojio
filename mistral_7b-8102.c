//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <err.h>
#include <errno.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10
#define BUFFER_SIZE 512
#define FILENAME "example.txt"

typedef struct {
    int file_fd;
    char buffer[BUFFER_SIZE];
} file_handler_t;

void check_error(int error_code) {
    if (error_code != 0) {
        warn("Error occurred: %s", strerror(error_code));
        exit(1);
    }
}

file_handler_t open_file(const char *filename, int flags, int mode) {
    int file_fd = open(filename, flags, mode);
    check_error(file_fd);

    file_handler_t file_handler = {file_fd, {0}};
    return file_handler;
}

void read_file(file_handler_t *file_handler) {
    ssize_t bytes_read = read(file_handler->file_fd, file_handler->buffer, BUFFER_SIZE);
    check_error(bytes_read);

    printf("Read %ld bytes from file: %.*s\n", bytes_read, (int)BUFFER_SIZE, file_handler->buffer);
}

void write_file(file_handler_t *file_handler, const char *data, size_t data_size) {
    ssize_t bytes_written = write(file_handler->file_fd, data, data_size);
    check_error(bytes_written);

    printf("Wrote %ld bytes to file\n", bytes_written);
}

void close_file(file_handler_t *file_handler) {
    close(file_handler->file_fd);
}

int main() {
    const char *data = "This is a test data to be written to the file.";

    file_handler_t file_handler = open_file(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    write_file(&file_handler, data, strlen(data) + 1);

    file_handler_t file_handler_for_reading = open_file(FILENAME, O_RDONLY, S_IRUSR | S_IRGRP | S_IROTH);
    read_file(&file_handler_for_reading);

    close_file(&file_handler);
    close_file(&file_handler_for_reading);

    return 0;
}