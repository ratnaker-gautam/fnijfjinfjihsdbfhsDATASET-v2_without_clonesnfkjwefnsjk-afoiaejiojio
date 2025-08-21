//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract metadata from a C file
void extractMetadata(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Get the number of lines
    int numLines = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)!= NULL) {
        numLines++;
    }

    // Get the number of comments
    int numComments = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "//")!= NULL) {
            numComments++;
        }
    }

    // Get the number of characters
    int numChars = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        numChars += strlen(line);
    }

    printf("File size: %ld bytes\n", size);
    printf("Number of lines: %d\n", numLines);
    printf("Number of comments: %d\n", numComments);
    printf("Number of characters: %d\n", numChars);

    fclose(file);
}

int main() {
    const char* filename = "example.c";
    extractMetadata(filename);
    return 0;
}