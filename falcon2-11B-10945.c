//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void extractMetadata(const char* filename) {
    // Open the file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return;
    }

    // Read the file into a buffer
    char buffer[1024];
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    fread(buffer, 1, size, file);

    // Close the file
    fclose(file);

    // Extract the metadata
    char* metadata = strstr(buffer, "#define __");
    if (metadata!= NULL) {
        // Trim the whitespace and find the start of the metadata
        char* start = metadata + 9;
        char* end = strstr(start, "__end__");
        if (end == NULL) {
            printf("Error finding end of metadata\n");
            return;
        }

        // Extract the metadata
        char* metadataStart = start;
        char* metadataEnd = end + 8;
        char* metadataValue = strstr(metadataStart, "=");
        if (metadataValue == NULL) {
            printf("Error finding '=' in metadata\n");
            return;
        }

        // Print the metadata
        printf("Metadata:\n");
        printf("Value: %s\n", metadataValue + 1);
        printf("Start: %s\n", metadataStart);
        printf("End: %s\n", metadataEnd);
    } else {
        printf("No metadata found in file\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    extractMetadata(argv[1]);

    return 0;
}