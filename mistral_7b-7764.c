//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <inttypes.h>

#define BIN_SIZE 4096
#define HEX_SIZE (BIN_SIZE * 2)

typedef struct {
    uint8_t data[BIN_SIZE];
    char hex[HEX_SIZE + 1];
} binary_hex;

void binary_to_hex(uint8_t binary[BIN_SIZE], binary_hex *result) {
    int i;
    char hex_digits[17] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

    for (i = 0; i < BIN_SIZE; i++) {
        result->hex[2 * i] = hex_digits[(binary[i] & 0xF0) >> 4];
        result->hex[2 * i + 1] = hex_digits[(binary[i] & 0x0F)];
    }
    result->hex[HEX_SIZE] = '\0';
}

void read_binary_file(const char *filename, binary_hex *result) {
    int fd;
    off_t file_size;

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    file_size = lseek(fd, 0, SEEK_END);
    lseek(fd, 0, SEEK_SET);

    if (file_size > BIN_SIZE) {
        fprintf(stderr, "File too large\n");
        exit(EXIT_FAILURE);
    }

    read(fd, result->data, file_size);
    close(fd);

    binary_to_hex(result->data, result);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <binary_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    binary_hex bin_hex;

    read_binary_file(argv[1], &bin_hex);

    printf("Hexadecimal representation of the binary file:\n");
    puts(bin_hex.hex);

    return EXIT_SUCCESS;
}