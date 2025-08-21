//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Function to extract metadata from a given file
void extract_metadata(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    // Read the first few bytes of the file to determine its type
    unsigned char magic[4];
    fread(magic, 1, 4, file);

    // Check if the file is a JPEG image
    if (magic[0] == 0xFF && magic[1] == 0xD8 && magic[2] == 0xFF) {
        fprintf(stdout, "File type: JPEG image\n");

        // Extract image dimensions and other metadata
        fseek(file, 0, SEEK_SET);
        while (!feof(file)) {
            unsigned char marker;
            fread(&marker, 1, 1, file);

            switch (marker) {
                case 0xD8:
                    fprintf(stdout, "SOI marker found\n");
                    break;
                case 0xD9:
                    fprintf(stdout, "EOI marker found\n");
                    break;
                case 0xDA:
                    fprintf(stdout, "SOF marker found\n");
                    break;
                case 0xDB:
                    fprintf(stdout, "DQT marker found\n");
                    break;
                case 0xDD:
                    fprintf(stdout, "DRI marker found\n");
                    break;
                default:
                    fprintf(stdout, "Unknown marker 0x%02X found\n", marker);
                    break;
            }
        }
    } else if (magic[0] == 0x1F && magic[1] == 0x8B) {
        fprintf(stdout, "File type: GNU compressed data\n");
    } else {
        fprintf(stdout, "File type: Unknown\n");
    }

    fclose(file);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    extract_metadata(argv[1]);

    return 0;
}