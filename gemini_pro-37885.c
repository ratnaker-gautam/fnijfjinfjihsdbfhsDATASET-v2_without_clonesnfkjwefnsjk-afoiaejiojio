//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Calculate the 16-bit checksum of a buffer
uint16_t checksum(const void *buf, size_t len)
{
    uint16_t sum = 0;
    const uint8_t *p = buf;

    while (len--) {
        sum += *p++;
        if (sum > 0xFFFF)  // Carry
            sum -= 0xFFFF;
    }

    return sum;
}

// Print the checksum as a hex string
void print_checksum(uint16_t sum)
{
    printf("Checksum: 0x%04X\n", sum);
}

int main(int argc, char *argv[])
{
    // Check for arguments
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    size_t len = ftell(fp);
    rewind(fp);

    // Allocate a buffer to hold the file data
    void *buf = malloc(len);
    if (buf == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read the file data into the buffer
    if (fread(buf, 1, len, fp) != len) {
        perror("fread");
        free(buf);
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);

    // Calculate the checksum
    uint16_t sum = checksum(buf, len);

    // Print the checksum
    print_checksum(sum);

    // Free the buffer
    free(buf);

    return EXIT_SUCCESS;
}