//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold metadata information
typedef struct {
    char *title;
    char *author;
    char *version;
    char *description;
} Metadata;

// Function to initialize Metadata with default values
Metadata* createMetadata() {
    Metadata *meta = (Metadata *)malloc(sizeof(Metadata));
    if (meta == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    meta->title = NULL;
    meta->author = NULL;
    meta->version = NULL;
    meta->description = NULL;
    return meta;
}

// Function to set metadata information
void setMetadata(Metadata *meta, const char *title, const char *author, const char *version, const char *description) {
    meta->title = strdup(title);
    meta->author = strdup(author);
    meta->version = strdup(version);
    meta->description = strdup(description);
}

// Function to free metadata information
void freeMetadata(Metadata *meta) {
    if (meta) {
        free(meta->title);
        free(meta->author);
        free(meta->version);
        free(meta->description);
        free(meta);
    }
}

// Function to print the metadata
void printMetadata(const Metadata *meta) {
    printf("Title       : %s\n", meta->title ? meta->title : "N/A");
    printf("Author      : %s\n", meta->author ? meta->author : "N/A");
    printf("Version     : %s\n", meta->version ? meta->version : "N/A");
    printf("Description : %s\n", meta->description ? meta->description : "N/A");
}

// Example of reading metadata from a file
void readMetadataFromFile(const char *filename, Metadata *meta) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return;
    }
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Title:", 6) == 0) {
            setMetadata(meta, line + 6, meta->author, meta->version, meta->description);
        } else if (strncmp(line, "Author:", 7) == 0) {
            setMetadata(meta, meta->title, line + 7, meta->version, meta->description);
        } else if (strncmp(line, "Version:", 8) == 0) {
            setMetadata(meta, meta->title, meta->author, line + 8, meta->description);
        } else if (strncmp(line, "Description:", 12) == 0) {
            setMetadata(meta, meta->title, meta->author, meta->version, line + 12);
        }
    }
    fclose(file);
}

// Main function to demonstrate the Metadata Extractor
int main() {
    Metadata *meta = createMetadata();
    setMetadata(meta, "Sample Program", "John Doe", "1.0", "This is a sample program to demonstrate metadata extraction.");

    // Print metadata to screen
    printf("Metadata Information:\n");
    printMetadata(meta);

    // Write metadata to file
    const char *filename = "metadata.txt";
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not create file: %s\n", filename);
        freeMetadata(meta);
        return EXIT_FAILURE;
    }
    fprintf(file, "Title: %s\nAuthor: %s\nVersion: %s\nDescription: %s\n", 
            meta->title, meta->author, meta->version, meta->description);
    fclose(file);

    // Read metadata from file
    Metadata *metaFromFile = createMetadata();
    readMetadataFromFile(filename, metaFromFile);

    // Print read metadata to screen
    printf("\nMetadata Read from File:\n");
    printMetadata(metaFromFile);

    // Cleanup
    freeMetadata(meta);
    freeMetadata(metaFromFile);
    
    return EXIT_SUCCESS;
}