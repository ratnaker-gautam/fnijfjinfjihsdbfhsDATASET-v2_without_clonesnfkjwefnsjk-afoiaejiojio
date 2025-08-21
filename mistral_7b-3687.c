//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BINARY_FILE "binary_input.bin"
#define SIZE 100

void print_binary(unsigned char *bin, int size) {
    for (int i = 0; i < size; ++i) {
        printf("%c", i % 2 == 0 ? ' ' : '0' + bin[i]);
    }
    printf("\n");
}

unsigned char bin_to_dec(unsigned char bin) {
    unsigned char dec = 0;
    for (int i = 0; i < 8; ++i) {
        dec += (bin & 1) << (7 - i);
        bin >>= 1;
    }
    return dec;
}

int main(int argc, char *argv[]) {
    int fd;
    unsigned char bin[SIZE];

    if ((fd = open(BINARY_FILE, O_RDONLY)) < 0) {
        perror("Error opening binary file");
        exit(EXIT_FAILURE);
    }

    ssize_t bytes_read = read(fd, bin, SIZE);
    if (bytes_read < 0) {
        perror("Error reading binary file");
        exit(EXIT_FAILURE);
    }

    close(fd);

    printf("Binary data:\n");
    print_binary(bin, SIZE);

    printf("Decimal values:\n");
    for (int i = 0; i < SIZE; i += 8) {
        printf("%d ", bin_to_dec(bin[i]));
    }
    putchar('\n');

    return EXIT_SUCCESS;
}