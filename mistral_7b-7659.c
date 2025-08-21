//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <math.h>

#define BLOCK_SIZE 1024
#define CHUNK_SIZE 64

typedef struct {
    unsigned char data[CHUNK_SIZE];
    unsigned int sum;
} ChecksumChunk;

void checksum_calculator(FILE *input_file, int *checksum) {
    size_t bytes_read;
    ChecksumChunk chunk;

    *checksum = 0;

    while ((bytes_read = fread(&chunk.data, sizeof(chunk.data), 1, input_file))) {
        for (int i = 0; i < CHUNK_SIZE; ++i) {
            *checksum ^= chunk.data[i];
            if ((i + 1) % 256 == 0) {
                *checksum = (~*checksum) & 0xFF;
            }
        }
        chunk.sum = *checksum;
    }

    if (feof(input_file)) {
        // For the last chunk with less than CHUNK_SIZE bytes
        for (int i = 0; i < (CHUNK_SIZE - bytes_read); ++i) {
            *checksum ^= 0;
            if ((i + 1) % 256 == 0) {
                *checksum = (~*checksum) & 0xFF;
            }
        }
    }
}

void print_checksum(int checksum) {
    char checksum_str[17];

    snprintf(checksum_str, sizeof(checksum_str), "%08x", checksum);
    printf("Checksum: %s\n", checksum_str);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (!input_file) {
        perror("Error opening input file");
        return 1;
    }

    int checksum = 0;
    checksum_calculator(input_file, &checksum);
    print_checksum(checksum);

    fclose(input_file);
    return 0;
}