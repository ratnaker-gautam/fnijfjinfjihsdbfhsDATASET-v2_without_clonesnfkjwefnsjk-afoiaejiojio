//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SECTOR_SIZE 512
#define MAX_SECTORS 1000000

uint8_t *buffer;

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the image file.
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Allocate memory for the buffer.
    buffer = malloc(SECTOR_SIZE);
    if (buffer == NULL) {
        perror("malloc");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Read the sectors from the image file.
    int sector_count = 0;
    while (fread(buffer, SECTOR_SIZE, 1, file) == 1) {
        // Check for the signature.
        if (memcmp(buffer, "\x55\xaa", 2) == 0) {
            // Found a sector!
            printf("Found sector %d\n", sector_count);

            // Write the sector to a file.
            char filename[256];
            sprintf(filename, "sector_%d.bin", sector_count);
            FILE *out = fopen(filename, "wb");
            if (out == NULL) {
                perror("fopen");
                fclose(file);
                free(buffer);
                return EXIT_FAILURE;
            }
            fwrite(buffer, SECTOR_SIZE, 1, out);
            fclose(out);
        }

        sector_count++;
        if (sector_count >= MAX_SECTORS) {
            break;
        }
    }

    // Free the buffer.
    free(buffer);

    // Close the image file.
    fclose(file);

    return EXIT_SUCCESS;
}