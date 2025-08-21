//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define KEY_SIZE 256
#define BLOCK_SIZE 16

void xor_key(unsigned char *plaintext, int length, unsigned char *key) {
    int i;
    for (i = 0; i < length; i++) {
        plaintext[i] ^= key[i % KEY_SIZE];
    }
}

void encrypt_file(char *input_file, char *output_file, unsigned char *key) {
    int input_fd, output_fd, bytes_read, bytes_written;
    struct stat file_stat;
    char *buffer;

    input_fd = open(input_file, O_RDONLY);
    fstat(input_fd, &file_stat);
    buffer = malloc(file_stat.st_size);

    read(input_fd, buffer, file_stat.st_size);

    xor_key(buffer, file_stat.st_size, key);

    output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    bytes_written = write(output_fd, buffer, file_stat.st_size);

    if (bytes_written != file_stat.st_size) {
        perror("Error writing to output file");
        exit(EXIT_FAILURE);
    }

    close(input_fd);
    close(output_fd);
    free(buffer);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    unsigned char key[KEY_SIZE];
    rand_bytes(key, KEY_SIZE);

    encrypt_file(argv[1], argv[2], key);

    printf("Encrypted %s -> %s using key:\n", argv[1], argv[2]);
    print_hex(key, KEY_SIZE);

    return EXIT_SUCCESS;
}

void print_hex(unsigned char *data, int length) {
    int i;
    for (i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

void rand_bytes(unsigned char *data, int length) {
    int i;
    for (i = 0; i < length; i++) {
        data[i] = rand() & 0xff;
    }
}