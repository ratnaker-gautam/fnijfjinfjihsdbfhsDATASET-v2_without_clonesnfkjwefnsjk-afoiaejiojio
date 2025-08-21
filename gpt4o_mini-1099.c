//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100

void print_usage(const char *progname) {
    printf("Usage: %s <directory> <output_file>\n", progname);
}

void recover_data(const char *directory, const char *output_file) {
    FILE *out_file = fopen(output_file, "wb");
    if (!out_file) {
        perror("Could not open output file for writing");
        return;
    }

    FILE *fp;
    char filename[256];
    unsigned char buffer[BLOCK_SIZE];
    size_t bytes_read;

    // Open each file in the specified directory
    for (int i = 0; i < MAX_FILES; ++i) {
        snprintf(filename, sizeof(filename), "%s/file%d.bin", directory, i);
        fp = fopen(filename, "rb");
        if (!fp) {
            continue;  // File doesn't exist, skip
        }

        // Read the file in BLOCK_SIZE chunks
        while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, fp)) > 0) {
            // Attempt to write the read data to the output file
            fwrite(buffer, 1, bytes_read, out_file);
        }
        fclose(fp);
    }

    fclose(out_file);
    printf("Data recovery completed. Recovered data saved to %s\n", output_file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *directory = argv[1];
    const char *output_file = argv[2];

    recover_data(directory, output_file);
    return EXIT_SUCCESS;
}