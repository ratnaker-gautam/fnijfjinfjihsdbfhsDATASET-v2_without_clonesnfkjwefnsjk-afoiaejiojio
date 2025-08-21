//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

typedef struct {
    char name[20];
    unsigned char hex[3];
} Byte;

void error_and_exit(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void print_usage_and_exit() {
    printf("Usage: %s <binary_file> <output_file>\n", __FILE__);
    exit(EXIT_FAILURE);
}

int main(int argc, char* argv[]) {
    if (argc != 3) print_usage_and_exit();

    int bin_fd = open(argv[1], O_RDONLY);
    if (bin_fd < 0) error_and_exit("Could not open binary file.");

    int out_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (out_fd < 0) error_and_exit("Could not open output file.");

    char bin_buffer[256];
    ssize_t bytes_read;

    Byte bytes[256];
    int index = 0;

    while ((bytes_read = read(bin_fd, bin_buffer, sizeof(bin_buffer))) > 0) {
        for (int i = 0; i < bytes_read; ++i) {
            bytes[index].name[0] = (i % 16) + '0' + ((i % 16) > 9 ? 'A' - 10 : 0);
            bytes[index].name[1] = (i / 16) % 16 + '0' + ((i / 16) % 16 > 9 ? 'A' - 10 : 0);
            bytes[index++].hex[0] = bin_buffer[i] >> 4 & 0xF;
            bytes[index--].hex[1] = bin_buffer[i] & 0xF;
            write(out_fd, &bytes[index], sizeof(Byte));
        }
    }

    close(bin_fd);
    close(out_fd);

    printf("Binary to hex conversion completed.\n");

    return EXIT_SUCCESS;
}