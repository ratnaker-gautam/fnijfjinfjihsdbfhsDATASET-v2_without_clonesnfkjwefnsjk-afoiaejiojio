//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void checksum(unsigned char *buffer, int length) {
    unsigned int sum = 0;
    for (int i = 0; i < length; i++) {
        sum += buffer[i];
    }
    printf("Checksum: 0x%x\n", sum);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char buffer[MAX_BUFFER_SIZE];
    int bytes_read;

    unsigned char checksum_buffer[8];
    unsigned int checksum = 0;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        // Process data in chunks to avoid memory issues
        for (int i = 0; i < bytes_read; i++) {
            checksum += buffer[i];
            buffer[i] = buffer[i] ^ 0x5a; // XOR each byte with 0x5a for demonstration purposes
        }
        checksum_buffer[0] = (checksum >> 0) & 0xff;
        checksum_buffer[1] = (checksum >> 8) & 0xff;
        checksum_buffer[2] = (checksum >> 16) & 0xff;
        checksum_buffer[3] = (checksum >> 24) & 0xff;

        // Print checksum after every chunk for demonstration purposes
        for (int i = 0; i < 4; i++) {
            printf("Checksum byte %d: 0x%x\n", i + 1, checksum_buffer[i]);
        }
    }

    if (feof(file)) {
        printf("End of file reached\n");
    } else {
        perror("Error reading file");
    }

    fclose(file);

    // Final checksum
    checksum = 0;
    for (int i = 0; i < bytes_read; i++) {
        checksum += buffer[i];
    }

    checksum_buffer[0] = (checksum >> 0) & 0xff;
    checksum_buffer[1] = (checksum >> 8) & 0xff;
    checksum_buffer[2] = (checksum >> 16) & 0xff;
    checksum_buffer[3] = (checksum >> 24) & 0xff;

    printf("Final checksum:\n");
    for (int i = 0; i < 4; i++) {
        printf("Checksum byte %d: 0x%x\n", i + 1, checksum_buffer[i]);
    }

    return 0;
}