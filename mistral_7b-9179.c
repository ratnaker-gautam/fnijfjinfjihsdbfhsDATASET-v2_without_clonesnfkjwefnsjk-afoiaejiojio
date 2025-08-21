//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdint.h>

#define BLOCK_SIZE 1024
#define CHUNK_SIZE 64

void checksum_file(const char *filename) {
    int fd;
    struct stat file_stat;
    char *buffer;
    uint8_t checksum[CHUNK_SIZE];
    size_t read_bytes;

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    fstat(fd, &file_stat);

    buffer = malloc(BLOCK_SIZE);
    if (buffer == NULL) {
        perror("Error allocating memory");
        close(fd);
        return;
    }

    memset(checksum, 0, CHUNK_SIZE);

    for (off_t file_pos = 0; file_pos < file_stat.st_size; file_pos += read_bytes) {
        if (file_pos + BLOCK_SIZE > file_stat.st_size)
            read_bytes = file_stat.st_size - file_pos;
        else
            read_bytes = BLOCK_SIZE;

        ssize_t bytes_read = read(fd, buffer, read_bytes);
        if (bytes_read < 0) {
            perror("Error reading file");
            free(buffer);
            close(fd);
            return;
        }

        for (size_t i = 0; i < read_bytes; ++i) {
            checksum[i % CHUNK_SIZE] ^= buffer[i];
        }
    }

    close(fd);
    free(buffer);

    for (size_t i = 0; i < CHUNK_SIZE; ++i) {
        printf("%02x", checksum[i]);
    }
    putchar('\n');
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    checksum_file(argv[1]);

    return 0;
}