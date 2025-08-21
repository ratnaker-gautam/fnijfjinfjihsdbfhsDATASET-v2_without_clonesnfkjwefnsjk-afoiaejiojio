//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 256
#define JPEG_HEADER_SIZE 20

typedef struct {
    int width;
    int height;
    char creation_date[MAX_METADATA_SIZE];
} ImageMetadata;

int read_jpeg_header(const char *filename, ImageMetadata *metadata) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file");
        return -1;
    }
    
    unsigned char header[JPEG_HEADER_SIZE];
    size_t bytesRead = fread(header, sizeof(unsigned char), JPEG_HEADER_SIZE, file);
    
    if (bytesRead < JPEG_HEADER_SIZE) {
        fclose(file);
        fprintf(stderr, "Not a valid JPEG file\n");
        return -1;
    }

    if (header[0] != 0xFF || header[1] != 0xD8) {
        fclose(file);
        fprintf(stderr, "Not a JPEG file\n");
        return -1;
    }

    // Skip to the Start of Frame (SOF0) segment
    while (1) {
        unsigned char marker[2];
        fread(marker, sizeof(unsigned char), 2, file);
        if (marker[0] != 0xFF) {
            fclose(file);
            fprintf(stderr, "Invalid marker\n");
            return -1;
        }
        if (marker[1] == 0xC0) { // SOF0 marker
            fseek(file, 3, SEEK_CUR); // Jump to height and width
            fread(&metadata->height, sizeof(unsigned short), 1, file);
            fread(&metadata->width, sizeof(unsigned short), 1, file);
            break;
        } else {
            fseek(file, 2, SEEK_CUR); // Skip the segment
            unsigned short length;
            fread(&length, sizeof(unsigned short), 1, file);
            fseek(file, ntohs(length) - 2, SEEK_CUR);
        }
    }

    fclose(file);
    return 0;
}

void print_metadata(const ImageMetadata *metadata) {
    printf("Image Width: %d pixels\n", metadata->width);
    printf("Image Height: %d pixels\n", metadata->height);
    // Note: Creation date parsing is not implemented; you can add EXIF parsing later.
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.jpg>\n", argv[0]);
        return EXIT_FAILURE;
    }

    ImageMetadata metadata = {0};
    if (read_jpeg_header(argv[1], &metadata) == 0) {
        print_metadata(&metadata);
    }

    return EXIT_SUCCESS;
}