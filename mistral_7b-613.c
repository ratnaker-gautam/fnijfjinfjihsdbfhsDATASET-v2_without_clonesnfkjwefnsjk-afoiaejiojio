//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BITS_PER_BYTE 8
#define NUM_BYTES 5

typedef struct {
    unsigned char data[NUM_BYTES];
} MyData;

void print_bitwise(unsigned char byte) {
    int i;
    printf("Bitwise representation of byte 0x%02X:\n", byte);
    for (i = 7; i >= 0; i--) {
        if ((byte & (1 << i)))
            printf("1");
        else
            printf("0");
        if ((i + 1) % 8 == 0 && i != 0)
            printf(" ");
    }
    printf("\n");
}

MyData read_file(const char *filename) {
    int fd;
    MyData data;
    ssize_t read_bytes;

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    read_bytes = read(fd, data.data, NUM_BYTES);
    if (read_bytes != NUM_BYTES) {
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }

    close(fd);

    return data;
}

int main() {
    char filename[] = "example.bin";
    MyData input;
    unsigned char byte;

    input = read_file(filename);

    printf("Content of file example.bin:\n");
    for (int i = 0; i < NUM_BYTES; i++) {
        printf("Byte %d: 0x%02X\n", i, input.data[i]);
        print_bitwise(input.data[i]);
    }

    printf("\nPerforming various bitwise operations on each byte:\n");
    for (int i = 0; i < NUM_BYTES; i++) {
        byte = input.data[i];

        printf("\nByte %d:\n", i);
        print_bitwise(byte);

        byte = byte << 1;
        printf("Left shift by 1:\n");
        print_bitwise(byte);

        byte = byte >> 1;
        printf("Right shift by 1:\n");
        print_bitwise(byte);

        byte = ~byte;
        printf("Bitwise NOT:\n");
        print_bitwise(byte);

        byte = byte & 0b01111111;
        printf("Bitwise AND with 0b01111111:\n");
        print_bitwise(byte);

        byte = byte | 0b10101010;
        printf("Bitwise OR with 0b10101010:\n");
        print_bitwise(byte);

        byte = byte ^ 0b11111111;
        printf("Bitwise XOR with 0b11111111:\n");
        print_bitwise(byte);
    }

    return EXIT_SUCCESS;
}