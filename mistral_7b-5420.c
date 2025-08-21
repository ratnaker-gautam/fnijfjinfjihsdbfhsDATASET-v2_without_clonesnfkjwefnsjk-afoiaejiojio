//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define KEY 0xDEADBEEF
#define BLOCK_SIZE 64

void die(const char *msg) {
    perror(msg);
    exit(1);
}

void encrypt_file(const char *input_file, const char *output_file) {
    int fd_in, fd_out;
    char buffer[BLOCK_SIZE];
    off_t file_size;

    fd_in = open(input_file, O_RDONLY);
    if (fd_in == -1) die("open input file");

    fd_out = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_out == -1) die("open output file");

    file_size = lseek(fd_in, 0, SEEK_END);
    if (file_size == -1) die("lseek input file");

    while (file_size > 0) {
        ssize_t read_bytes = read(fd_in, buffer, sizeof(buffer));
        if (read_bytes == -1) die("read input file");

        for (int i = 0; i < read_bytes; i++)
            buffer[i] ^= KEY;

        write(fd_out, buffer, read_bytes);
        file_size -= read_bytes;
    }

    close(fd_in);
    close(fd_out);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    encrypt_file(argv[1], argv[2]);

    return 0;
}