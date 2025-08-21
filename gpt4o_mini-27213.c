//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define BUFFER_SIZE 1024

typedef struct {
    char filename[256];
    long size;
    char type[50];
} FileInfo;

void printFileInfo(FileInfo *fileInfo, int count) {
    printf("Metadata of Files:\n");
    printf("--------------------------------------------------\n");
    printf("| %-30s | %-10s | %-20s |\n", "Filename", "Size (bytes)", "File Type");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-30s | %-10ld | %-20s |\n", fileInfo[i].filename, fileInfo[i].size, fileInfo[i].type);
    }
    printf("--------------------------------------------------\n");
}

void extractFileMetadata(const char *filename, FileInfo *fileInfo, int *count) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    // Getting file size
    fseek(file, 0, SEEK_END);
    fileInfo[*count].size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // Getting file extension
    const char *dot = strrchr(filename, '.');
    if (dot) {
        snprintf(fileInfo[*count].type, sizeof(fileInfo[*count].type), "%s", dot + 1);
    } else {
        snprintf(fileInfo[*count].type, sizeof(fileInfo[*count].type), "Unknown");
    }
    
    // Saving filename
    snprintf(fileInfo[*count].filename, sizeof(fileInfo[*count].filename), "%s", filename);
    
    fclose(file);
    (*count)++;
}

void configureFileExtraction(FileInfo *fileInfo, int *count) {
    char input[BUFFER_SIZE];
    printf("Enter up to %d file names (type 'done' to finish):\n", MAX_FILES);
    while (*count < MAX_FILES) {
        printf("File %d: ", *count + 1);
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline
        
        if (strcmp(input, "done") == 0) {
            break;
        }
        
        extractFileMetadata(input, fileInfo, count);
    }
}

int main() {
    FileInfo fileInfo[MAX_FILES];
    int count = 0;

    configureFileExtraction(fileInfo, &count);
    printFileInfo(fileInfo, count);

    return 0;
}