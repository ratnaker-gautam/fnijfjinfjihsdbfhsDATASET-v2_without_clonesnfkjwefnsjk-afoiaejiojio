//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned short marker[2];
    unsigned short length;
    unsigned short height;
    unsigned short width;
} JPEGHeader;

// Function to read JPEG header
int read_jpeg_header(FILE *file, JPEGHeader *header) {
    if (fread(header->marker, sizeof(unsigned short), 2, file) != 2) {
        perror("Error reading JPEG marker");
        return -1;
    }
    
    if (header->marker[0] != 0xFFD8) {
        fprintf(stderr, "Not a valid JPEG file\n");
        return -1;
    }

    while (1) {
        if (fread(&(header->length), sizeof(unsigned short), 1, file) != 1) {
            perror("Error reading length");
            return -1;
        }
        header->length = ntohs(header->length); // Convert to Host Byte Order

        if (fread(header->marker + 1, sizeof(unsigned short), 1, file) != 1) {
            perror("Error reading marker");
            return -1;
        }

        if (header->marker[1] == 0xC0 || header->marker[1] == 0xC1) {
            fseek(file, 1, SEEK_CUR); // Skip the precision byte
            if (fread(&(header->height), sizeof(unsigned short), 1, file) != 1) {
                perror("Error reading height");
                return -1;
            }
            if (fread(&(header->width), sizeof(unsigned short), 1, file) != 1) {
                perror("Error reading width");
                return -1;
            }
            header->height = ntohs(header->height);
            header->width = ntohs(header->width);
            break;
        } else {
            fseek(file, header->length - 2, SEEK_CUR); // Skip the rest of the segment
        }
    }
    return 0;
}

// Function to print metadata
void print_metadata(const char *filename, JPEGHeader *header) {
    printf("Metadata for %s:\n", filename);
    printf("  - Image width: %d pixels\n", header->width);
    printf("  - Image height: %d pixels\n", header->height);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image_file.jpeg>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    JPEGHeader header;
    if (read_jpeg_header(file, &header) == 0) {
        print_metadata(argv[1], &header);
    } else {
        fprintf(stderr, "Failed to extract metadata from %s\n", argv[1]);
    }

    fclose(file);
    return EXIT_SUCCESS;
}