//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("fopen");
        return 1;
    }

    // Read the file header.
    unsigned char header[1024];
    size_t header_size = fread(header, 1, 1024, file);
    if (header_size != 1024) {
        fprintf(stderr, "fread: failed to read file header\n");
        fclose(file);
        return 1;
    }

    // Check the file type.
    unsigned char file_type = header[0];
    if (file_type != 'P' && file_type != 'I') {
        fprintf(stderr, "Invalid file type: %c\n", file_type);
        fclose(file);
        return 1;
    }

    // Read the file width and height.
    unsigned short width = (header[1] << 8) | header[2];
    unsigned short height = (header[3] << 8) | header[4];

    // Read the file depth.
    unsigned char depth = header[5];

    // Read the file palette.
    unsigned char palette[768];
    if (file_type == 'P') {
        size_t palette_size = fread(palette, 1, 768, file);
        if (palette_size != 768) {
            fprintf(stderr, "fread: failed to read file palette\n");
            fclose(file);
            return 1;
        }
    }

    // Print the file metadata.
    printf("File type: %c\n", file_type);
    printf("Width: %u\n", width);
    printf("Height: %u\n", height);
    printf("Depth: %u\n", depth);
    if (file_type == 'I') {
        printf("Palette: none\n");
    } else {
        printf("Palette:\n");
        for (int i = 0; i < 768; i += 24) {
            printf("  %02x %02x %02x\n", palette[i], palette[i + 1], palette[i + 2]);
        }
    }

    // Read the file data.
    unsigned char data[width * height * depth / 8];
    size_t data_size = fread(data, 1, width * height * depth / 8, file);
    if (data_size != width * height * depth / 8) {
        fprintf(stderr, "fread: failed to read file data\n");
        fclose(file);
        return 1;
    }

    // Close the file.
    fclose(file);

    // Write the file metadata to a text file.
    FILE *metadata_file = fopen("metadata.txt", "w");
    if (!metadata_file) {
        perror("fopen");
        return 1;
    }

    fprintf(metadata_file, "File type: %c\n", file_type);
    fprintf(metadata_file, "Width: %u\n", width);
    fprintf(metadata_file, "Height: %u\n", height);
    fprintf(metadata_file, "Depth: %u\n", depth);
    if (file_type == 'I') {
        fprintf(metadata_file, "Palette: none\n");
    } else {
        fprintf(metadata_file, "Palette:\n");
        for (int i = 0; i < 768; i += 24) {
            fprintf(metadata_file, "  %02x %02x %02x\n", palette[i], palette[i + 1], palette[i + 2]);
        }
    }

    // Close the metadata file.
    fclose(metadata_file);

    return 0;
}