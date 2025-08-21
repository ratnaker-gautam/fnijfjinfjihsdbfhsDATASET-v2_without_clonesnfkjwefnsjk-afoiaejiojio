//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BIN_SIZE 256
#define STR_SIZE 256

void binary_to_string(unsigned char *binary, char *string) {
    int i = 0;
    for (; binary[i]; i++) {
        if (binary[i] >> 7) {
            string[i] = '1';
        } else {
            string[i] = '0';
        }

        if (!(i % 8)) {
            string[++i] = ' ';
        }
    }

    string[++i] = '\0';
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <binary file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Error opening binary file");
        exit(EXIT_FAILURE);
    }

    struct stat file_stat;
    if (fstat(fd, &file_stat) < 0) {
        perror("Error getting file size");
        exit(EXIT_FAILURE);
    }

    unsigned char binary[BIN_SIZE];
    ssize_t bytes_read = read(fd, binary, file_stat.st_size);
    if (bytes_read != file_stat.st_size) {
        perror("Error reading binary file");
        exit(EXIT_FAILURE);
    }

    close(fd);

    char string[STR_SIZE];
    binary_to_string(binary, string);

    printf("Binary: %s\n", argv[1]);
    printf("String: %s\n", string);

    return EXIT_SUCCESS;
}