//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: optimized
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t signature;
    uint32_t file_size;
    uint32_t reserved_1;
    uint32_t reserved_2;
    uint32_t offset_data;
    uint32_t header_size;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t compression;
    uint32_t size_image;
    int32_t x_pixels_per_meter;
    int32_t y_pixels_per_meter;
    uint32_t colors_used;
    uint32_t colors_important;
} bmp_header;

bool read_bmp_header(FILE *fp, bmp_header *header) {
    if (fread(header, sizeof(bmp_header), 1, fp) != 1) {
        return false;
    }

    // Check the signature for valid BMP file
    if (header->signature != 0x4D42) {
        return false;
    }

    return true;
}

int main() {
    FILE *fp;
    bmp_header header;

    fp = fopen("image.bmp", "rb");
    if (!fp) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }

    if (!read_bmp_header(fp, &header)) {
        fprintf(stderr, "Error reading header.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    printf("File Signature: %08x\n", header.signature);
    printf("File Size: %d bytes\n", header.file_size);
    printf("Width: %d pixels\n", header.width);
    printf("Height: %d pixels\n", header.height);

    return 0;
}