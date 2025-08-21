//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: portable
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024

typedef uint8_t byte;

void swap_bytes(byte *data, size_t length) {
    size_t i, j;
    byte temp;

    for (i = 0; i < length / 2; i++) {
        j = length - i - 1;
        temp = data[i];
        data[i] = data[j];
        data[j] = temp;
    }
}

void checksum_file(const char *filename) {
    FILE *file;
    byte buffer[BLOCK_SIZE];
    size_t read_bytes;
    uint32_t checksum = 0xFFFF;

    if ((file = fopen(filename, "rb")) == NULL) {
        perror("Error opening file");
        return;
    }

    while ((read_bytes = fread(buffer, sizeof(byte), BLOCK_SIZE, file)) > 0) {
        size_t i;
        for (i = 0; i < read_bytes; i++) {
            checksum += buffer[i];
        }
    }

    fclose(file);

    swap_bytes((byte *)&checksum, sizeof(checksum));
    printf("Checksum for '%s': 0x%04x\n", filename, checksum);
}

void checksum_data(const byte *data, size_t length) {
    uint32_t checksum = 0xFFFF;

    for (size_t i = 0; i < length; i++) {
        checksum += data[i];
    }

    swap_bytes((byte *)&checksum, sizeof(checksum));
    printf("Checksum for data: 0x%04x\n", checksum);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    checksum_file(argv[1]);

    const byte test_data[] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
        0x18, 0x19
    };

    checksum_data(test_data, sizeof(test_data));

    return 0;
}