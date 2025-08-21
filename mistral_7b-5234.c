//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024
#define CHECKSUM_SIZE 4

void my_checksum(unsigned char *buffer, int length) {
    unsigned int sum = 0;
    for (int i = 0; i < length; i++) {
        sum += buffer[i];
    }

    // Add the final carry to the checksum
    sum = (sum >> 32) + (sum & 0xFFFFFFFF);

    // Store the checksum in a byte array in little endian format
    unsigned char checksum[CHECKSUM_SIZE];
    for (int i = 0; i < CHECKSUM_SIZE; i++) {
        checksum[i] = sum & 0xFF;
        sum >>= 8;
    }

    // Output the checksum
    for (int i = 0; i < CHECKSUM_SIZE; i++) {
        printf("%02X", checksum[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char buffer[MAX_BUFFER_SIZE];
    int length = 0;

    while ((length += fread(buffer + length, 1, MAX_BUFFER_SIZE - length, file)) > 0) {
        unsigned char *current_buffer = (unsigned char *)buffer;
        my_checksum(current_buffer, length);
    }

    if (feof(file)) {
        // All data was read successfully
    } else {
        perror("Error reading file");
        fclose(file);
        return 1;
    }

    fclose(file);
    return 0;
}