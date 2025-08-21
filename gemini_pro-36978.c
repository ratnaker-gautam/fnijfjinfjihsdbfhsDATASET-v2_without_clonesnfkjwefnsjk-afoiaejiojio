//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structure to store file information
typedef struct FileInfo {
    char* name;
    int size;
    unsigned char* data;
} FileInfo;

// List of files to be recovered
FileInfo** files;
int numFiles;

// Function to read disk image
void readDiskImage(char* filename) {
    // Open disk image file
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening disk image file");
        exit(1);
    }

    // Get file size
    fseek(fp, 0, SEEK_END);
    int fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    // Allocate memory to store disk image
    unsigned char* data = (unsigned char*)malloc(fileSize);
    if (data == NULL) {
        perror("Error allocating memory");
        exit(1);
    }

    // Read disk image into memory
    size_t bytesRead = fread(data, 1, fileSize, fp);
    if (bytesRead != fileSize) {
        perror("Error reading disk image");
        exit(1);
    }

    // Close disk image file
    fclose(fp);

    // Parse disk image and extract files
    parseDiskImage(data, fileSize);
}

// Function to parse disk image and extract files
void parseDiskImage(unsigned char* data, int size) {
    // Initialize file list
    files = (FileInfo**)malloc(sizeof(FileInfo*) * 10);
    numFiles = 0;

    // Iterate over disk image data
    int offset = 0;
    while (offset < size) {
        // Get file name
        char* name = (char*)(data + offset);
        offset += strlen(name) + 1;

        // Get file size
        int size = *(int*)(data + offset);
        offset += sizeof(int);

        // Get file data
        unsigned char* data = (unsigned char*)(data + offset);
        offset += size;

        // Add file to list
        files[numFiles] = (FileInfo*)malloc(sizeof(FileInfo));
        files[numFiles]->name = strdup(name);
        files[numFiles]->size = size;
        files[numFiles]->data = data;
        numFiles++;
    }
}

// Function to recover files
void recoverFiles() {
    // Create directory to store recovered files
    mkdir("recovered", 0777);

    // Iterate over files and write them to disk
    for (int i = 0; i < numFiles; i++) {
        // Open file for writing
        FILE* fp = fopen(files[i]->name, "wb");
        if (fp == NULL) {
            perror("Error opening file for writing");
            continue;
        }

        // Write file data to disk
        fwrite(files[i]->data, 1, files[i]->size, fp);

        // Close file
        fclose(fp);
    }
}

// Main function
int main(int argc, char** argv) {
    // Check arguments
    if (argc < 2) {
        printf("Usage: %s <disk image file>\n", argv[0]);
        exit(1);
    }

    // Read disk image
    readDiskImage(argv[1]);

    // Recover files
    recoverFiles();

    // Clean up
    for (int i = 0; i < numFiles; i++) {
        free(files[i]->name);
        free(files[i]->data);
        free(files[i]);
    }
    free(files);

    return 0;
}