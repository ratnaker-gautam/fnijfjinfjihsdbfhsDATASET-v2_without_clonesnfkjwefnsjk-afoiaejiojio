//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <jpeglib.h>
#include <string.h>

void print_usage() {
    printf("Usage: ./metadata_extractor <image_path>\n");
}

// Function to retrieve JPEG metadata
int extract_jpeg_metadata(const char *filename, long *file_size, int *width, int *height) {
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;
    
    FILE *infile = fopen(filename, "rb");
    if (!infile) {
        fprintf(stderr, "Cannot open %s\n", filename);
        return 0;
    }
    
    // Get file size
    fseek(infile, 0, SEEK_END);
    *file_size = ftell(infile);
    fseek(infile, 0, SEEK_SET);
    
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);
    
    jpeg_stdio_src(&cinfo, infile);
    jpeg_read_header(&cinfo, TRUE);
    
    *width = cinfo.image_width;
    *height = cinfo.image_height;

    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(infile);
    
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    const char *image_path = argv[1];
    long file_size = 0;
    int width = 0, height = 0;

    if (!extract_jpeg_metadata(image_path, &file_size, &width, &height)) {
        fprintf(stderr, "Failed to extract metadata from %s\n", image_path);
        return EXIT_FAILURE;
    }

    printf("Image Metadata:\n");
    printf("File Path: %s\n", image_path);
    printf("File Size: %ld bytes\n", file_size);
    printf("Dimensions: %dx%d pixels\n", width, height);

    return EXIT_SUCCESS;
}