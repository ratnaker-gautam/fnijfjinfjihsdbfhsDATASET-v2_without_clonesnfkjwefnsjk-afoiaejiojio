//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_FILE_SIZE (1024 * 1024)
#define BUFFER_SIZE (1024)
#define FILENAME "example.txt"

struct file_data {
    char filename[256];
    int file_size;
    char *buffer;
    int fd;
};

void error_exit(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int create_file(const char *filename) {
    int fd = open(filename, O_CREAT | O_TRUNC | O_RDWR, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        error_exit("Error creating file");
    }
    return fd;
}

void read_file(int fd, struct file_data *file_data) {
    ssize_t read_bytes;

    file_data->buffer = malloc(BUFFER_SIZE);
    if (!file_data->buffer) {
        error_exit("Error allocating memory for buffer");
    }

    read_bytes = read(fd, file_data->buffer, BUFFER_SIZE);
    if (read_bytes < 0) {
        error_exit("Error reading file");
    }

    file_data->file_size = lseek(fd, 0, SEEK_END);
    lseek(fd, 0, SEEK_SET);
}

void write_file(int fd, struct file_data *file_data) {
    ssize_t written_bytes;

    written_bytes = write(fd, file_data->buffer, file_data->file_size);
    if (written_bytes < file_data->file_size) {
        error_exit("Error writing to file");
    }
}

int main() {
    struct file_data file_data;

    strcpy(file_data.filename, FILENAME);
    file_data.fd = create_file(file_data.filename);

    read_file(file_data.fd, &file_data);
    printf("File size: %d bytes\n", file_data.file_size);

    strcat(file_data.buffer, "Hello, world!");
    file_data.file_size += strlen("Hello, world!");

    write_file(file_data.fd, &file_data);

    close(file_data.fd);
    free(file_data.buffer);

    return EXIT_SUCCESS;
}