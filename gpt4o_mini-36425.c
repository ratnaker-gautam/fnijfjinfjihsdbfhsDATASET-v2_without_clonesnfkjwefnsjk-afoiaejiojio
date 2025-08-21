//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files and the maximum filename length
#define MAX_FILES 100
#define MAX_FILENAME 50

// Structure to represent a file in the filesystem
typedef struct {
    char name[MAX_FILENAME];
    int size; // File size in bytes
    int isDirectory; // 1 if it's a directory, 0 if it's a file
} File;

// Structure to represent a filesystem
typedef struct {
    File files[MAX_FILES];
    int count; // Current number of files
} FileSystem;

// Function to initialize the FileSystem
void initFileSystem(FileSystem* fs) {
    fs->count = 0;
}

// Function to create a file
void createFile(FileSystem* fs, const char* filename, int size, int isDirectory) {
    if (fs->count >= MAX_FILES) {
        printf("Error: File system is full!\n");
        return;
    }
    strcpy(fs->files[fs->count].name, filename);
    fs->files[fs->count].size = size;
    fs->files[fs->count].isDirectory = isDirectory;
    fs->count++;
    printf("File created: %s (Size: %d bytes, %s)\n", filename, size, isDirectory ? "Directory" : "File");
}

// Function to delete a file
void deleteFile(FileSystem* fs, const char* filename) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            // Shift files to the left to remove the deleted file
            for (int j = i; j < fs->count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->count--;
            printf("File deleted: %s\n", filename);
            return;
        }
    }
    printf("Error: File not found: %s\n", filename);
}

// Function to list all files in the FileSystem
void listFiles(FileSystem* fs) {
    if (fs->count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->count; i++) {
        printf(" - %s (Size: %d bytes, %s)\n", fs->files[i].name, fs->files[i].size, fs->files[i].isDirectory ? "Directory" : "File");
    }
}

// Function to search for a file
void searchFile(FileSystem* fs, const char* filename) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("File found: %s (Size: %d bytes, %s)\n", fs->files[i].name, fs->files[i].size, fs->files[i].isDirectory ? "Directory" : "File");
            return;
        }
    }
    printf("File not found: %s\n", filename);
}

// Main function for the simulation
int main() {
    FileSystem fs;
    initFileSystem(&fs);
    
    // Example usage of the FileSystem
    createFile(&fs, "document.txt", 2048, 0);
    createFile(&fs, "photos", 0, 1);
    createFile(&fs, "music.mp3", 5000, 0);
    listFiles(&fs);

    searchFile(&fs, "document.txt");
    deleteFile(&fs, "music.mp3");
    listFiles(&fs);

    // Add more files
    createFile(&fs, "project", 0, 1);
    createFile(&fs, "notes.txt", 1024, 0);
    listFiles(&fs);

    // Delete a directory (should show an error message)
    deleteFile(&fs, "photos");

    // Clean up and exit
    return 0;
}