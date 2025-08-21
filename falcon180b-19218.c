//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define structure for metadata
typedef struct {
    char *filename;
    int filesize;
    char *date;
    char *author;
    char *title;
} Metadata;

// Function to extract metadata
Metadata *extract_metadata(FILE *file) {
    Metadata *metadata = malloc(sizeof(Metadata));
    char line[1024];
    char *token;

    // Read file until metadata is found
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "filename")!= NULL) {
            token = strtok(line, " ");
            metadata->filename = strdup(token);
        } else if (strstr(line, "filesize")!= NULL) {
            token = strtok(line, " ");
            metadata->filesize = atoi(token);
        } else if (strstr(line, "date")!= NULL) {
            token = strtok(line, " ");
            metadata->date = strdup(token);
        } else if (strstr(line, "author")!= NULL) {
            token = strtok(line, " ");
            metadata->author = strdup(token);
        } else if (strstr(line, "title")!= NULL) {
            token = strtok(line, " ");
            metadata->title = strdup(token);
        }
    }

    return metadata;
}

// Function to print metadata
void print_metadata(Metadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("File Size: %d bytes\n", metadata->filesize);
    printf("Date: %s\n", metadata->date);
    printf("Author: %s\n", metadata->author);
    printf("Title: %s\n", metadata->title);
}

// Main function
int main(int argc, char *argv[]) {
    FILE *file;
    Metadata *metadata;

    // Check if file name is provided
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open file
    file = fopen(argv[1], "r");

    // Check if file is opened successfully
    if (file == NULL) {
        printf("Error: Failed to open file.\n");
        return 1;
    }

    // Extract metadata
    metadata = extract_metadata(file);

    // Check if metadata is extracted successfully
    if (metadata == NULL) {
        printf("Error: Failed to extract metadata.\n");
        return 1;
    }

    // Print metadata
    print_metadata(metadata);

    // Free memory
    free(metadata->filename);
    free(metadata->date);
    free(metadata->author);
    free(metadata->title);
    free(metadata);

    // Close file
    fclose(file);

    return 0;
}