//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold file metadata
typedef struct {
    char filename[100];
    size_t size;
    char creation_date[20];
    char modification_date[20];
    char owner[100];
} FileMetadata;

// Function to extract file metadata
FileMetadata extract_metadata(const char *filename) {
    FileMetadata metadata;
    strcpy(metadata.filename, filename);

    // Simulating file size (in bytes) for the example
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Failed to open file");
        strcpy(metadata.filename, "Error");
        return metadata;
    }

    fseek(file, 0, SEEK_END);
    metadata.size = ftell(file);
    rewind(file);

    // Simulated metadata
    strcpy(metadata.creation_date, "2023-01-01");
    strcpy(metadata.modification_date, "2023-10-10");
    strcpy(metadata.owner, "user@example.com");

    fclose(file);
    return metadata;
}

// Function to display file metadata
void display_metadata(const FileMetadata *metadata) {
    if (strcmp(metadata->filename, "Error") == 0) {
        printf("Could not retrieve file metadata.\n");
        return;
    }
    printf("File Metadata for: %s\n", metadata->filename);
    printf("Size: %lu bytes\n", metadata->size);
    printf("Creation Date: %s\n", metadata->creation_date);
    printf("Modification Date: %s\n", metadata->modification_date);
    printf("Owner: %s\n", metadata->owner);
    printf("------------------------------\n");
}

// Function to list all files in a directory
void list_files(const char *directory, FileMetadata* metadata_list, int* count) {
    FILE *fp;
    char command[256];

    // Prepare a shell command to list files in the given directory
    sprintf(command, "ls %s", directory);
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }

    char filename[100];
    *count = 0;
    while (fgets(filename, sizeof(filename), fp) != NULL) {
        // Remove newline character from filename
        filename[strcspn(filename, "\n")] = 0;
        
        // Extract metadata for each file
        metadata_list[*count] = extract_metadata(filename);
        (*count)++;
    }

    pclose(fp);
}

// Main function
int main(int argc, char *argv[]) {
    // Check command line arguments
    if (argc != 2) {
        printf("Usage: %s <directory_path>\n", argv[0]);
        return 1;
    }

    char *directory = argv[1];
    
    FileMetadata metadata_list[100];
    int count = 0;

    // List files in the directory and extract their metadata
    list_files(directory, metadata_list, &count);

    // Display extracted metadata for all files
    for (int i = 0; i < count; i++) {
        display_metadata(&metadata_list[i]);
    }

    return 0;
}