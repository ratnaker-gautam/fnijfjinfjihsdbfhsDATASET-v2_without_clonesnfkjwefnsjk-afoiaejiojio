//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define SOI 0xD8 // Start Of Image marker
#define APP0 0xE0 // Application marker
#define JPG_HEADER_SIZE 20 // Size of JPEG header to read

void print_usage(char *program) {
    printf("Usage: %s <image.jpg>\n", program);
}

uint16_t read_marker(FILE *file) {
    uint8_t marker[2];
    fread(marker, 1, 2, file);
    return (marker[0] << 8) | marker[1];
}

void extract_jpeg_metadata(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    uint16_t marker;
    size_t read_bytes = 0;

    // Read and validate SOI marker
    read_bytes = fread(&marker, 1, 2, file);
    if (read_bytes != 2 || marker != (SOI << 8 | SOI)) {
        printf("Not a valid JPEG file.\n");
        fclose(file);
        return;
    }
    
    // Read through markers to find APP0 segment and image dimensions
    while ((marker = read_marker(file)) != EOF) {
        if (marker == (APP0 << 8 | 0x00)) {
            printf("Found JPEG APP0 Marker.\n");
        } else if ((marker & 0xFF00) == 0xC0 || (marker & 0xFF00) == 0xC2) {
            // If SOF0 or SOF2 marker found, read image dimensions
            fseek(file, 3, SEEK_CUR); // Skip the length field and precision
            uint16_t height, width;
            fread(&height, 2, 1, file);
            fread(&width, 2, 1, file);
            printf("Image Width: %d, Height: %d\n", ntohs(width), ntohs(height));
            break;
        } else {
            // Skip the marker and its associated length
            uint16_t length;
            fread(&length, 2, 1, file);
            fseek(file, ntohs(length) - 2, SEEK_CUR);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    extract_jpeg_metadata(argv[1]);
    return EXIT_SUCCESS;
}