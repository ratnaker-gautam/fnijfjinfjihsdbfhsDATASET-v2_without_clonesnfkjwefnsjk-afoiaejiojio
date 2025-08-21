//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate checksum using a simple algorithm
unsigned short calculate_checksum(const char *data, size_t length) {
    unsigned long sum = 0;
    unsigned short *word = (unsigned short *)data;

    // Sum the words (2 bytes each)
    for (size_t i = 0; i < length / 2; i++) {
        sum += *(word + i);
    }
    
    // Add leftover byte if the length is odd
    if (length % 2 == 1) {
        sum += (unsigned char)data[length - 1];
    }

    // Add the carry to the least significant bit
    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }

    return (unsigned short)~sum;
}

// Function to print the checksum as hexadecimal
void print_checksum(const char *data, size_t length) {
    unsigned short checksum = calculate_checksum(data, length);
    printf("Checksum: 0x%04X\n", checksum);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    size_t filesize = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = (char *)malloc(filesize);
    if(!buffer) {
        fclose(file);
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    fread(buffer, 1, filesize, file);
    fclose(file);

    printf("File size: %zu bytes\n", filesize);
    print_checksum(buffer, filesize);

    // Print the hex dump of the file content
    printf("\nHex Dump:\n");
    for (size_t i = 0; i < filesize; i++) {
        printf("%02X ", (unsigned char)buffer[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    if (filesize % 16 != 0) {
        printf("\n");
    }

    free(buffer);
    return EXIT_SUCCESS;
}