//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* Function prototype to calculate checksum */
uint32_t calculate_checksum(FILE *file);
void print_statistics(uint32_t checksum, size_t bytes_read);

/* Entry point of the program */
int main(int argc, char *argv[]) {
    /* Variable setup */
    FILE *file;
    uint32_t checksum;
    
    /* Check for the correct number of arguments */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Open the file */
    file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    /* Calculate the checksum */
    checksum = calculate_checksum(file);
    fclose(file);

    /* Print statistics */
    print_statistics(checksum, ftell(file));

    return EXIT_SUCCESS;
}

/* Function to calculate the checksum */
uint32_t calculate_checksum(FILE *file) {
    uint32_t checksum = 0;
    unsigned char buffer[256];
    size_t bytes_read;

    /* Reading the file and computing checksum */
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            checksum += buffer[i];
        }
    }

    /* Modulo operation to keep checksum in a certain range */
    checksum %= 256; // Wrap around to store within a byte range
    return checksum;
}

/* Function to print statistics */
void print_statistics(uint32_t checksum, size_t bytes_read) {
    /* Printing results */
    printf("Checksum Calculation Results:\n");
    printf("===============================\n");
    printf("Total Bytes Read: %zu\n", bytes_read);
    printf("Final Checksum: 0x%02X\n", checksum);
    printf("===============================\n");

    /* Providing statistical insights */
    printf("Statistical Insights:\n");
    printf("===================================\n");
    printf("Checksum Value as Binary: ");
    
    /* Print checksum in binary */
    for (int i = 7; i >= 0; i--) {
        printf("%d", (checksum >> i) & 1);
    }
    printf("\n");

    if (checksum % 2 == 0) {
        printf("The checksum is even.\n");
    } else {
        printf("The checksum is odd.\n");
    }

    printf("Modulo 16 Value: %u\n", checksum % 16);
    printf("Higher Order Nibble: %u\n", (checksum >> 4) & 0x0F);
    printf("Lower Order Nibble: %u\n", checksum & 0x0F);
    printf("===================================\n");
}