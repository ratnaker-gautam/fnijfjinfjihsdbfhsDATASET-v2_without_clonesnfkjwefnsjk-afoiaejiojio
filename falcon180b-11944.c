//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

// Define a structure to hold metadata information
typedef struct {
    char *filename;
    int filesize;
    char *mimetype;
} Metadata;

// Function to extract metadata from a file
Metadata extract_metadata(char *filename) {
    FILE *file;
    Metadata meta;
    char buffer[1024];

    // Open the file for reading
    file = fopen(filename, "rb");
    if (file == NULL) {
        meta.filename = "Error: Could not open file";
        meta.filesize = 0;
        meta.mimetype = "application/octet-stream";
        return meta;
    }

    // Read the first few bytes of the file to determine the file size
    fseek(file, 0, SEEK_END);
    meta.filesize = ftell(file);
    rewind(file);

    // Read the first few bytes of the file to determine the MIME type
    fread(buffer, 1, 1024, file);
    if (strstr(buffer, "<?xml")!= NULL) {
        meta.mimetype = "application/xml";
    } else if (strstr(buffer, "<!DOCTYPE")!= NULL) {
        meta.mimetype = "text/html";
    } else if (strstr(buffer, "GIF")!= NULL) {
        meta.mimetype = "image/gif";
    } else if (strstr(buffer, "JFIF")!= NULL) {
        meta.mimetype = "image/jpeg";
    } else if (strstr(buffer, "PNG")!= NULL) {
        meta.mimetype = "image/png";
    } else {
        meta.mimetype = "application/octet-stream";
    }

    // Close the file
    fclose(file);

    // Set the filename
    meta.filename = filename;

    // Return the metadata
    return meta;
}

// Function to print metadata
void print_metadata(Metadata meta) {
    printf("Filename: %s\n", meta.filename);
    printf("File size: %d bytes\n", meta.filesize);
    printf("MIME type: %s\n", meta.mimetype);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    Metadata meta = extract_metadata(argv[1]);
    print_metadata(meta);

    return 0;
}