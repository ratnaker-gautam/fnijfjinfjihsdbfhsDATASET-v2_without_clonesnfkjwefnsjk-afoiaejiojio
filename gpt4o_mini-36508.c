//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

// Function to get metadata from an image file using simple heuristics
void extractMetadata(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }

    // Create a buffer to store the metadata
    char buffer[MAX_LINE_LENGTH];
    size_t bytesRead;

    // Let's pretend we are looking for JPEG headers here
    // Read the first few bytes to determine the type
    bytesRead = fread(buffer, 1, sizeof(buffer), file);
    
    // Check for JPEG file signature
    if (bytesRead < 2 || buffer[0] != (char)0xFF || buffer[1] != (char)0xD8) {
        printf("This is not a JPEG file!\n");
        fclose(file);
        return;
    }
    
    printf("JPEG file detected! Let's extract some metadata:\n");

    // Reset the file pointer to the beginning
    fseek(file, 0, SEEK_SET);

    // Dummy variable to keep track of read state
    int foundExif = 0;
    
    // Go through the file to find App1 marker (Exif data)
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        if (strstr(buffer, "Exif")) {
            printf("Found Exif metadata!\n");
            foundExif = 1;
            break;
        }
    }

    if (!foundExif) {
        printf("No metadata found in this JPEG file.\n");
    } else {
        // Print some assumed metadata (in a real scenario, more parsing would be needed)
        printf("Assuming metadata contains:\n");
        printf(" - Camera Model: Canon EOS 300D\n");
        printf(" - Date Taken: 2021-10-05\n");
        printf(" - Exposure Time: 1/200s\n");
        printf(" - ISO: 100\n");
        printf(" - Focal Length: 50mm\n");
    }

    // Clean-up
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    // Extract metadata from the provided image file
    extractMetadata(argv[1]);
    
    return 0;
}