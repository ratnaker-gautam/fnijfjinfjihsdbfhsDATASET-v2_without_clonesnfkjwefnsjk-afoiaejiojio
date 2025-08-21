//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: mathematical
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 64
#define CHUNK_SIZE 512

typedef uint8_t byte;
typedef uint32_t checksum;

checksum _mm_crc32_u8(checksum crc, byte b) {
    crc = crc ^ (uint32_t)b;
    for (int i = 8; i > 0; --i) {
        crc = crc & 0x80000000 ? (crc << 1 ^ 0x04C11DB7) : (crc << 1);
    }
    return crc;
}

void process_file(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file");
        return;
    }

    checksum crc = 0xFFFFFFFF;
    size_t bytes_read = 0;
    byte buffer[BLOCK_SIZE];

    while (1) {
        size_t size = fread(buffer, sizeof(byte), CHUNK_SIZE, fp);
        if (size == 0) {
            break;
        }
        bytes_read += size;

        for (size_t i = 0; i < size; ++i) {
            crc = _mm_crc32_u8(crc, buffer[i]);
        }
    }

    fclose(fp);

    printf("File '%s' checksum:\n", filename);
    printf("%08X\n", crc);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    process_file(argv[1]);

    return 0;
}