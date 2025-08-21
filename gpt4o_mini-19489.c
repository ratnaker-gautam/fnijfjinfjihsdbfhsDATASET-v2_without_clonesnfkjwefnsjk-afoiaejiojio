//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *filename;
    char *metadata;
} FileMetadata;

void extractMetadata(const char *filename, FileMetadata *fileData) {
    // Simulating metadata extraction
    if (strstr(filename, ".jpg") != NULL) {
        fileData->metadata = "JPEG Image, 1920x1080, 300 DPI";
    } else if (strstr(filename, ".png") != NULL) {
        fileData->metadata = "PNG Image, 1920x1080, 128-bit color";
    } else if (strstr(filename, ".mp3") != NULL) {
        fileData->metadata = "MP3 Audio, 320 Kbps, Artist: Unknown";
    } else if (strstr(filename, ".mp4") != NULL) {
        fileData->metadata = "MP4 Video, 1920x1080, 30 fps";
    } else {
        fileData->metadata = "Unknown file type or metadata not available.";
    }
}

void readFileList(const char *path, char **fileList, int *count) {
    FILE *filePtr = fopen(path, "r");
    if (filePtr == NULL) {
        fprintf(stderr, "Error: Could not open file list.\n");
        exit(EXIT_FAILURE);
    }

    char buffer[256];
    *count = 0;
    while (fgets(buffer, sizeof(buffer), filePtr) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        fileList[*count] = strdup(buffer);
        (*count)++;
    }
    fclose(filePtr);
}

void freeFileList(char **fileList, int count) {
    for (int i = 0; i < count; i++) {
        free(fileList[i]);
    }
}

void printMetadata(const FileMetadata *fileData) {
    printf("Filename: %s\n", fileData->filename);
    printf("Metadata: %s\n", fileData->metadata);
}

int main() {
    char *fileList[100];
    int fileCount = 0;

    const char *fileListPath = "files.txt"; // List of files
    readFileList(fileListPath, fileList, &fileCount);

    for (int i = 0; i < fileCount; i++) {
        FileMetadata fileData;
        fileData.filename = fileList[i];
        
        extractMetadata(fileData.filename, &fileData);
        printMetadata(&fileData);
        
        free(fileData.metadata); // Freeing the allocated memory for metadata if needed
        free(fileList[i]);
    }

    return 0;
}