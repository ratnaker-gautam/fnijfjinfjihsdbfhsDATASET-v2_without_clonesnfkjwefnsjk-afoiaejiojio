//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/* Compute the checksum of a given data buffer. */
uint32_t calculate_checksum(const uint8_t *data, size_t length) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += data[i];
    }
    return checksum;
}

/* Print a checksum in a human-readable format. */
void print_checksum(uint32_t checksum) {
    printf("Checksum: 0x%08X\n", checksum);
}

/* Main function. */
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Open the file. */
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    /* Get the file size. */
    fseek(file, 0, SEEK_END);
    size_t length = ftell(file);
    rewind(file);

    /* Allocate a buffer for the file data. */
    uint8_t *data = malloc(length);
    if (data == NULL) {
        perror("malloc");
        fclose(file);
        return EXIT_FAILURE;
    }

    /* Read the file data into the buffer. */
    if (fread(data, length, 1, file) != 1) {
        perror("fread");
        fclose(file);
        free(data);
        return EXIT_FAILURE;
    }

    /* Close the file. */
    fclose(file);

    /* Compute the checksum. */
    uint32_t checksum = calculate_checksum(data, length);

    /* Print the checksum. */
    print_checksum(checksum);

    /* Free the buffer. */
    free(data);

    return EXIT_SUCCESS;
}