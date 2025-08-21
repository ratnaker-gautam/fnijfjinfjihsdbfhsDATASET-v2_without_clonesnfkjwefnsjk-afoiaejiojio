//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *fileName;
    char *mimeType;
    long fileSize;
    char *creationTime;
    char *lastModifiedTime;
} FileMetadata;

void initializeMetadata(FileMetadata *metadata, const char *fileName) {
    metadata->fileName = strdup(fileName);
    metadata->mimeType = NULL; // Start with no mime type yet
    metadata->fileSize = 0;    // File size to be calculated later
    metadata->creationTime = NULL; // Initialize to NULL
    metadata->lastModifiedTime = NULL; // Initialize to NULL
}

void setMimeType(FileMetadata *metadata, const char *mimeType) {
    if (metadata->mimeType) {
        free(metadata->mimeType);
    }
    metadata->mimeType = strdup(mimeType);
}

void setFileSize(FileMetadata *metadata, long size) {
    metadata->fileSize = size;
}

void setCreationTime(FileMetadata *metadata, const char *creationTime) {
    if (metadata->creationTime) {
        free(metadata->creationTime);
    }
    metadata->creationTime = strdup(creationTime);
}

void setLastModifiedTime(FileMetadata *metadata, const char *modifiedTime) {
    if (metadata->lastModifiedTime) {
        free(metadata->lastModifiedTime);
    }
    metadata->lastModifiedTime = strdup(modifiedTime);
}

void displayMetadata(const FileMetadata *metadata) {
    printf("File Name: %s\n", metadata->fileName);
    printf("MIME Type: %s\n", metadata->mimeType ? metadata->mimeType : "Unknown");
    printf("File Size: %ld bytes\n", metadata->fileSize);
    printf("Creation Time: %s\n", metadata->creationTime ? metadata->creationTime : "Unknown");
    printf("Last Modified Time: %s\n", metadata->lastModifiedTime ? metadata->lastModifiedTime : "Unknown");
}

void freeMetadata(FileMetadata *metadata) {
    free(metadata->fileName);
    free(metadata->mimeType);
    free(metadata->creationTime);
    free(metadata->lastModifiedTime);
}

void extractMetadata(const char *filePath) {
    FileMetadata metadata;
    initializeMetadata(&metadata, filePath);

    // Simulating metadata extraction
    setMimeType(&metadata, "text/plain");
    setFileSize(&metadata, 2048); // Simulating a file size
    setCreationTime(&metadata, "2023-10-01 10:00:00");
    setLastModifiedTime(&metadata, "2023-10-15 12:00:00");

    displayMetadata(&metadata);
    freeMetadata(&metadata);
}

void simulateFileOperations() {
    const char *files[] = {
        "document.txt",
        "image.png",
        "video.mp4",
        "audio.mp3",
        "archive.zip"
    };
    
    size_t numFiles = sizeof(files) / sizeof(files[0]);
    
    for (size_t i = 0; i < numFiles; i++) {
        printf("\nExtracting metadata for: %s\n", files[i]);
        extractMetadata(files[i]);
    }
}

int main() {
    printf("Decentralized C Metadata Extractor Example\n");
    simulateFileOperations();
    return 0;
}