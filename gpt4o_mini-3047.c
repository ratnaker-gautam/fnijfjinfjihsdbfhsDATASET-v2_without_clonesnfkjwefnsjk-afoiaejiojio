//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <jpeglib.h>

typedef struct {
    unsigned int width;
    unsigned int height;
    unsigned int color_space;
} ImageMetadata;

void extract_jpeg_metadata(const char *filename, ImageMetadata *metadata) {
    struct jpeg_decompress_struct info;
    struct jpeg_error_mgr err;

    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    info.err = jpeg_std_error(&err);
    jpeg_create_decompress(&info);
    jpeg_stdio_src(&info, file);
    jpeg_read_header(&info, TRUE);
    
    metadata->width = info.image_width;
    metadata->height = info.image_height;
    metadata->color_space = info.jpeg_color_space;

    jpeg_finish_decompress(&info);
    jpeg_destroy_decompress(&info);
    fclose(file);
}

void print_metadata(const ImageMetadata *metadata) {
    printf("Image Metadata:\n");
    printf("Width: %u pixels\n", metadata->width);
    printf("Height: %u pixels\n", metadata->height);
    printf("Color Space: %u\n", metadata->color_space);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *image_file = argv[1];
    ImageMetadata metadata;

    extract_jpeg_metadata(image_file, &metadata);
    print_metadata(&metadata);

    return EXIT_SUCCESS;
}