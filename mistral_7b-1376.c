//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BLOCK_SIZE 4096
#define HEADER_SIZE 512

typedef struct header_t {
    char magic[8];
    off_t data_length;
    off_t structure_length;
} header_t;

void print_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        print_error("Could not open file");
    }

    char buffer[BLOCK_SIZE];
    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size < HEADER_SIZE) {
        close(fd);
        print_error("File size is too small to contain a header");
    }

    lseek(fd, 0, SEEK_SET);
    header_t header;
    if (read(fd, &header, sizeof(header)) != sizeof(header)) {
        close(fd);
        print_error("Could not read header");
    }

    if (memcmp(header.magic, "MY_FORMAT", 8) != 0) {
        close(fd);
        printf("Unsupported file format\n");
        exit(EXIT_FAILURE);
    }

    off_t data_offset = HEADER_SIZE;
    size_t data_length = header.data_length;

    if (data_length > file_size - data_offset) {
        close(fd);
        print_error("Data length exceeds file size");
    }

    char *data = malloc(data_length);
    if (data == NULL) {
        close(fd);
        print_error("Could not allocate memory for data");
    }

    ssize_t bytes_read = read(fd, buffer, BLOCK_SIZE);
    size_t bytes_left = data_length;

    while (bytes_left > 0) {
        size_t chunk_size = bytes_left > BLOCK_SIZE ? BLOCK_SIZE : bytes_left;
        memcpy(data + data_length - bytes_left, buffer, chunk_size);
        bytes_left -= chunk_size;
        bytes_read = read(fd, buffer, BLOCK_SIZE);
        if (bytes_read <= 0) {
            free(data);
            close(fd);
            print_error("Error reading data");
        }
    }

    printf("Recovered %llu bytes of data\n", (unsigned long long)data_length);
    fwrite(data, data_length, 1, stdout);

    free(data);
    close(fd);

    return EXIT_SUCCESS;
}