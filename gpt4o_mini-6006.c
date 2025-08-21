//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

// Struct to hold image metadata
typedef struct {
    char filename[256]; // file name
    int width;         // image width
    int height;        // image height
    int size;          // file size in bytes
} ImageMetadata;

// Function to extract JPEG size and dimensions from the file
int extract_jpeg_metadata(const char* filename, ImageMetadata* metadata) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    // Read file size
    fseek(file, 0, SEEK_END);
    metadata->size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // Check JPEG header
    unsigned char header[2];
    fread(header, sizeof(unsigned char), 2, file);
    if (header[0] != 0xFF || header[1] != 0xD8) {
        fprintf(stderr, "Not a valid JPEG file: %s\n", filename);
        fclose(file);
        return -2;
    }
    
    // Read JPEG segments to find the SOF0 segment (start of frame)
    int found = 0;
    while (!found) {
        unsigned char segment[2];
        fread(segment, sizeof(unsigned char), 2, file);
        if (feof(file)) {
            break;
        }

        // Check if it's the SOF0 segment (0xC0)
        if (segment[0] == 0xFF && segment[1] == 0xC0) {
            // Skip the length word (2 bytes)
            fseek(file, 3, SEEK_CUR);

            // Read height and width (2 bytes each)
            fread(&metadata->height, sizeof(unsigned short), 1, file);
            fread(&metadata->width, sizeof(unsigned short), 1, file);

            found = 1;
        } else {
            // Read the next segment length (2 bytes)
            unsigned char length[2];
            fread(length, sizeof(unsigned char), 2, file);
            int segment_length = (length[0] << 8) | length[1];

            // Skip the entire segment
            fseek(file, segment_length - 2, SEEK_CUR);
        }
    }

    // Close the file
    fclose(file);
    return 0;
}

// Function to print image metadata
void print_metadata(const ImageMetadata* metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Width: %d px\n", metadata->width);
    printf("Height: %d px\n", metadata->height);
    printf("Size: %d bytes\n", metadata->size);
}

int main() {
    char input_filename[256];
    ImageMetadata metadata;

    printf("Enter the JPEG file name: ");
    if (fgets(input_filename, sizeof(input_filename), stdin) != NULL) {
        // Remove trailing newline character
        input_filename[strcspn(input_filename, "\n")] = 0;
        
        // Set the filename in metadata
        strncpy(metadata.filename, input_filename, sizeof(metadata.filename));
        
        // Extract metadata
        if (extract_jpeg_metadata(input_filename, &metadata) == 0) {
            // Print the extracted metadata
            print_metadata(&metadata);
        } else {
            fprintf(stderr, "Failed to extract metadata from %s\n", input_filename);
        }
    } else {
        fprintf(stderr, "Error reading filename\n");
    }

    return 0;
}