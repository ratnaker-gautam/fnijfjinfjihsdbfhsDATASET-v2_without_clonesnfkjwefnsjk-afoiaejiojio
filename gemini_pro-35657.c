//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: Linus Torvalds
// Linus Torvalds style C Checksum Calculator

#include <stdio.h>
#include <stdint.h>

// Calculate the checksum of a buffer
uint32_t checksum(const void *buf, size_t size)
{
    const uint8_t *p = buf;
    uint32_t sum = 0;

    while (size--) {
        sum += *p++;
    }

    return sum;
}

// Print a usage message
void usage(const char *progname)
{
    printf("Usage: %s <filename>\n", progname);
    printf("Calculates the checksum of a file.\n");
}

// Main function
int main(int argc, char *argv[])
{
    // Check the number of arguments
    if (argc != 2) {
        usage(argv[0]);
        return 1;
    }

    // Open the file
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    size_t size = ftell(fp);
    rewind(fp);

    // Allocate a buffer to hold the file contents
    uint8_t *buf = malloc(size);
    if (buf == NULL) {
        perror("malloc");
        fclose(fp);
        return 1;
    }

    // Read the file contents into the buffer
    if (fread(buf, 1, size, fp) != size) {
        perror("fread");
        fclose(fp);
        free(buf);
        return 1;
    }

    // Close the file
    fclose(fp);

    // Calculate the checksum of the buffer
    uint32_t checksum_value = checksum(buf, size);

    // Print the checksum
    printf("Checksum: %u\n", checksum_value);

    // Free the buffer
    free(buf);

    return 0;
}