//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <jpeglib.h>
#include <string.h>
#include <sys/stat.h>

void print_metadata(const char *filename) {
    struct stat file_stat;
    if(stat(filename, &file_stat) != 0) {
        perror("Unable to access file");
        return;
    }

    // Get file size
    long file_size = file_stat.st_size;

    // Create a JPEG error handler
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;

    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);

    // Open the JPEG file
    FILE *infile = fopen(filename, "rb");
    if (infile == NULL) {
        fprintf(stderr, "Can't open %s\n", filename);
        return;
    }

    jpeg_stdio_src(&cinfo, infile);
    jpeg_read_header(&cinfo, TRUE);
    
    // Start decompression
    jpeg_start_decompress(&cinfo);
    
    // Get width, height, and color space
    int width = cinfo.output_width;
    int height = cinfo.output_height;
    int color_space = cinfo.out_color_space;

    // Prepare to print out metadata
    const char *color_space_str;
    switch (color_space) {
        case JCS_GRAYSCALE: 
            color_space_str = "Grayscale"; break;
        case JCS_RGB: 
            color_space_str = "RGB"; break;
        case JCS_YCbCr: 
            color_space_str = "YCbCr"; break;
        default: 
            color_space_str = "Unknown"; break;
    }

    // Print metadata to console
    printf("Metadata for %s:\n", filename);
    printf("File Size: %ld bytes\n", file_size);
    printf("Width: %d pixels\n", width);
    printf("Height: %d pixels\n", height);
    printf("Color Space: %s\n", color_space_str);

    // Cleanup
    jpeg_finish_decompress(&cinfo);
    fclose(infile);
    jpeg_destroy_decompress(&cinfo);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <image-file.jpeg>\n", argv[0]);
        return EXIT_FAILURE;
    }

    print_metadata(argv[1]);
    
    return EXIT_SUCCESS;
}