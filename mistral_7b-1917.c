//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define KEY_SIZE (sizeof(int32_t))
#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int fd_in = open(argv[1], O_RDONLY);
    if (fd_in == -1) {
        perror("Error opening file");
        return 1;
    }

    struct stat st;
    if (fstat(fd_in, &st) == -1) {
        perror("Error getting file size");
        close(fd_in);
        return 1;
    }

    int32_t key = st.st_size;
    int fd_out = open(argv[1], O_WRONLY | O_TRUNC | O_CREAT, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_out == -1) {
        perror("Error creating output file");
        close(fd_in);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    int read_bytes;

    while ((read_bytes = read(fd_in, buffer, BUFFER_SIZE)) > 0) {
        for (size_t i = 0; i < read_bytes; ++i) {
            buffer[i] = buffer[i] ^ key;
        }
        write(fd_out, buffer, read_bytes);
    }

    close(fd_in);
    close(fd_out);

    printf("File encrypted with key: %d\n", key);

    return 0;
}