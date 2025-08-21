//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_METADATA_LENGTH 256

typedef struct {
    char fileName[MAX_METADATA_LENGTH];
    char dateCreated[MAX_METADATA_LENGTH];
    char author[MAX_METADATA_LENGTH];
    char description[MAX_METADATA_LENGTH];
} FileMetadata;

void initMetadata(FileMetadata* meta, const char* fileName) {
    strncpy(meta->fileName, fileName, MAX_METADATA_LENGTH);
    strncpy(meta->dateCreated, "Not Set", MAX_METADATA_LENGTH);
    strncpy(meta->author, "Unknown", MAX_METADATA_LENGTH);
    strncpy(meta->description, "No Description", MAX_METADATA_LENGTH);
}

void updateMetadata(FileMetadata* meta, const char* dateCreated,
                    const char* author, const char* description) {
    strncpy(meta->dateCreated, dateCreated, MAX_METADATA_LENGTH);
    strncpy(meta->author, author, MAX_METADATA_LENGTH);
    strncpy(meta->description, description, MAX_METADATA_LENGTH);
}

void displayMetadata(const FileMetadata* meta) {
    printf("File Name: %s\n", meta->fileName);
    printf("Date Created: %s\n", meta->dateCreated);
    printf("Author: %s\n", meta->author);
    printf("Description: %s\n", meta->description);
}

void extractMetadataFromFile(const char* filePath, FileMetadata* meta) {
    // Simulated extracting metadata (in reality, you would read the file)
    initMetadata(meta, filePath);
    // Simulated values for the sake of this example
    updateMetadata(meta, "2023-10-07", "John Doe", "Sample File Metadata Extractor");
}

void writeMetadataToFile(const FileMetadata* meta) {
    FILE *file = fopen("metadata_output.txt", "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for writing.\n");
        exit(1);
    }
    
    fprintf(file, "File Name: %s\n", meta->fileName);
    fprintf(file, "Date Created: %s\n", meta->dateCreated);
    fprintf(file, "Author: %s\n", meta->author);
    fprintf(file, "Description: %s\n\n", meta->description);

    fclose(file);
}

int main() {
    char* files[MAX_FILES] = {
        "document.pdf",
        "image.png",
        "presentation.ppt",
        "data.csv",
        "script.py"
    };

    FileMetadata metadata[MAX_FILES];

    // Process files and extract metadata
    for (int i = 0; i < 5; i++) {
        printf("Extracting metadata for: %s\n", files[i]);
        extractMetadataFromFile(files[i], &metadata[i]);
        displayMetadata(&metadata[i]);
        writeMetadataToFile(&metadata[i]);
    }

    printf("Metadata extraction completed. Check 'metadata_output.txt' for details.\n");
    return 0;
}