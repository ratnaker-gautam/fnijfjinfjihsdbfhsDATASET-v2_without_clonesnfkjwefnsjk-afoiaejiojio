//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// function to extract metadata from a file
int extractMetadata(const char* filename, char* metadata) {
    // open the file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    // read the file and extract the metadata
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        if (strstr(buffer, "C")!= NULL) {
            // extract the metadata and store it in the buffer
            strncpy(metadata, buffer, strlen(buffer));
            metadata[strlen(buffer)] = '\0';
            break;
        }
    }

    // close the file
    fclose(file);

    // return the extracted metadata
    return 0;
}

int main() {
    // declare variables
    char filename[256];
    char metadata[256];
    int result;

    // prompt the user for the filename
    printf("Enter the filename: ");
    fgets(filename, sizeof(filename), stdin);

    // extract the metadata from the file
    result = extractMetadata(filename, metadata);

    // print the extracted metadata
    if (result == 0) {
        printf("Metadata: %s\n", metadata);
    } else {
        printf("Error extracting metadata\n");
    }

    return 0;
}