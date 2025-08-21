//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define KEY "mysecretkey123"
#define BLOCK_SIZE 64

void encrypt_block(unsigned char *block, int key_len) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        block[i] ^= KEY[(i % key_len)];
    }
}

void decrypt_block(unsigned char *block, int key_len) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        block[i] ^= KEY[(i % key_len)];
    }
}

void read_file_into_buffer(char *filename, unsigned char *buffer, size_t buffer_size) {
    int fd = open(filename, O_RDONLY);
    ssize_t bytes_read;

    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    bytes_read = read(fd, buffer, buffer_size);
    close(fd);

    if (bytes_read < 0) {
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }
}

void write_buffer_to_file(char *filename, unsigned char *buffer, size_t buffer_size) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd < 0) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }

    if (write(fd, buffer, buffer_size) < 0) {
        perror("Error writing to file");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    unsigned char input_buffer[BLOCK_SIZE];
    unsigned char output_buffer[BLOCK_SIZE];

    read_file_into_buffer(argv[1], input_buffer, sizeof(input_buffer));

    for (int i = 0; i < sizeof(input_buffer) / BLOCK_SIZE; i++) {
        encrypt_block(input_buffer + i * BLOCK_SIZE, strlen(KEY));
    }

    write_buffer_to_file(argv[2], input_buffer, sizeof(input_buffer));

    return EXIT_SUCCESS;
}