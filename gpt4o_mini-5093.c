//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA 256
#define MAX_FILES 100

typedef struct {
    char name[MAX_METADATA];
    char type[MAX_METADATA];
    size_t size;
    char creationDate[MAX_METADATA];
} FileMetadata;

void printMetadata(const FileMetadata *file) {
    printf("File Name: %s\n", file->name);
    printf("File Type: %s\n", file->type);
    printf("File Size: %zu bytes\n", file->size);
    printf("Creation Date: %s\n", file->creationDate);
}

void extractMetadata(const char *filePath, FileMetadata *metadata) {
    // Simulating metadata extraction
    // In realistic settings, more sophisticated techniques would be used,
    // including reading the file and interpreting its attributes.
    
    strcpy(metadata->name, filePath);
    
    // File type extraction logic
    const char *dot = strrchr(filePath, '.');
    if(dot) {
        strcpy(metadata->type, dot + 1);
    } else {
        strcpy(metadata->type, "Unknown");
    }
    
    // Simulating file size and creation date
    metadata->size = rand() % 100000; // Size up to 100,000 bytes
    strcpy(metadata->creationDate, "2023-01-01"); // Placeholder date
}

void readFilesFromDirectory(const char *dir, char files[MAX_FILES][MAX_METADATA], int *fileCount) {
    // This function will pretend to read files from a directory
    // In a real-world scenario, you might use opendir, readdir, and closedir from dirent.h
    // Here, we're hardcoding some filenames for demonstration purposes.
    
    strcpy(files[0], "file1.txt");
    strcpy(files[1], "file2.jpeg");
    strcpy(files[2], "file3.mp3");
    strcpy(files[3], "file4.docx");

    *fileCount = 4; // Simulating that we found 4 files
}

int main() {
    char *directoryPath = "./sample_directory"; // Placeholder directory path
    char files[MAX_FILES][MAX_METADATA];
    int fileCount = 0;
    FileMetadata fileMetadata[MAX_FILES];

    // Read files from a directory (simulated)
    readFilesFromDirectory(directoryPath, files, &fileCount);

    printf("Extracting Metadata for Files in Directory: %s\n", directoryPath);
    for (int i = 0; i < fileCount; i++) {
        extractMetadata(files[i], &fileMetadata[i]);
        printMetadata(&fileMetadata[i]);
        printf("\n");
    }

    return 0;
}