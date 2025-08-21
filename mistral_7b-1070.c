//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: futuristic
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef uint8_t byte;

void print_binary(byte value) {
    for (int i = 7; i >= 0; --i)
        putchar(i < (value >> 7) ? '1' : '0');
    putchar('\n');
}

uint16_t futuristic_checksum(const byte* data, size_t length) {
    uint16_t result = 0xFFFF;
    for (size_t i = 0; i < length; ++i) {
        byte temp = data[i];
        for (int j = 0; j < 8; ++j) {
            bool carry = result & 0x0001;
            result >>= 1;
            result ^= (temp & (1 << (7 - j))) ^ carry;
        }
    }
    return result;
}

void print_checksum(const byte* data, size_t length) {
    printf("Data: ");
    for (size_t i = 0; i < length; ++i) {
        printf("%02X ", data[i]);
    }
    printf("\nChecksum: ");
    print_binary(futuristic_checksum(data, length));
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    rewind(file);

    byte* data = malloc(file_size);
    if (!data) {
        perror("Error allocating memory");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(data, 1, file_size, file);
    if (bytes_read != file_size) {
        fprintf(stderr, "Error reading file: %d bytes read, %d expected\n",
                bytes_read, file_size);
        free(data);
        fclose(file);
        return 1;
    }

    print_checksum(data, file_size);

    free(data);
    fclose(file);

    return 0;
}