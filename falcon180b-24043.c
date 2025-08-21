//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: immersive
#include <stdio.h>

// Define a structure for metadata
typedef struct {
    int width;
    int height;
    char *author;
    char *title;
} Metadata;

// Define a function to extract metadata from a file
Metadata extract_metadata(FILE *file) {
    Metadata metadata = {0};

    // Read the first 4 bytes to get the width
    fseek(file, 0, SEEK_SET);
    fread(&metadata.width, 4, 1, file);

    // Read the next 4 bytes to get the height
    fread(&metadata.height, 4, 1, file);

    // Read the next 80 bytes to get the author and title
    char buffer[80] = {0};
    fread(buffer, 1, 80, file);
    metadata.author = strtok(buffer, ",");
    metadata.title = strtok(NULL, ",");

    return metadata;
}

int main() {
    // Open the input file
    FILE *input_file = fopen("input.jpg", "rb");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    // Extract metadata from the input file
    Metadata metadata = extract_metadata(input_file);

    // Print the extracted metadata
    printf("Width: %d\n", metadata.width);
    printf("Height: %d\n", metadata.height);
    printf("Author: %s\n", metadata.author);
    printf("Title: %s\n", metadata.title);

    // Close the input file
    fclose(input_file);

    return 0;
}