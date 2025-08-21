//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 1024
#define ADDR_SIZE 4

typedef uint8_t byte;
typedef uint32_t word;

void checksum(const void *data, size_t size, uint32_t *sum) {
    const byte *ptr = data;
    word temp = 0xFFFF;

    while (size--) {
        temp += *ptr++;
        if (temp & 0x00008000) {
            temp = (temp & 0xFFFF) + (temp >> 16);
        }
    }

    *sum = ~temp;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    size_t file_size = ftell(fp);
    rewind(fp);

    byte buffer[BLOCK_SIZE];
    uint32_t sum = 0;

    while (file_size) {
        size_t read_size = (file_size > BLOCK_SIZE) ? BLOCK_SIZE : file_size;
        size_t remain = fread(buffer, 1, read_size, fp);

        if (remain != read_size) {
            fprintf(stderr, "Error reading data from file\n");
            fclose(fp);
            return 1;
        }

        checksum(buffer, read_size, &sum);
        file_size -= read_size;
    }

    fclose(fp);

    printf("File checksum: 0x%08x\n", sum);

    return 0;
}