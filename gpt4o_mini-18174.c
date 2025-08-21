//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <jpeglib.h>

void print_jpeg_metadata(const char *filename) {
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;

    // Set up the error handler
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);

    // Open the JPEG file
    FILE *infile = fopen(filename, "rb");
    if (!infile) {
        fprintf(stderr, "Error: cannot open %s\n", filename);
        return;
    }

    // Read the JPEG file
    jpeg_stdio_src(&cinfo, infile);
    jpeg_read_header(&cinfo, TRUE);

    // Display metadata
    printf("Metadata for %s:\n", filename);
    printf("  - Image width: %d pixels\n", cinfo.image_width);
    printf("  - Image height: %d pixels\n", cinfo.image_height);
    printf("  - Number of color components: %d\n", cinfo.num_components);
    switch (cinfo.jpeg_color_space) {
        case JCS_GRAYSCALE:
            printf("  - Color space: Grayscale\n");
            break;
        case JCS_RGB:
            printf("  - Color space: RGB\n");
            break;
        case JCS_YCbCr:
            printf("  - Color space: YCbCr\n");
            break;
        default:
            printf("  - Color space: Unknown\n");
    }

    // Clean up
    jpeg_destroy_decompress(&cinfo);
    fclose(infile);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <jpeg_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Extract metadata for each provided JPEG file
    for (int i = 1; i < argc; i++) {
        printf("\nExtracting metadata from: %s\n", argv[i]);
        print_jpeg_metadata(argv[i]);
    }

    return EXIT_SUCCESS;
}