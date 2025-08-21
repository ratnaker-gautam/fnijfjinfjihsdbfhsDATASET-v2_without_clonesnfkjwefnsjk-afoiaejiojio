//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 20

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem* fs) {
    fs->file_count = 0;
}

int createFile(FileSystem* fs, const char* name, int size) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: File limit reached.\n");
        return -1;
    }

    if (size <= 0) {
        printf("Error: Invalid file size.\n");
        return -1;
    }

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return -1;
        }
    }

    strncpy(fs->files[fs->file_count].name, name, MAX_FILENAME_LENGTH);
    fs->files[fs->file_count].size = size;
    fs->file_count++;
    printf("File '%s' created with size %d bytes.\n", name, size);
    return 0;
}

int deleteFile(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("File '%s' deleted.\n", fs->files[i].name);
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            return 0;
        }
    }
    printf("Error: File not found.\n");
    return -1;
}

void listFiles(FileSystem* fs) {
    printf("Listing Files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s : %d bytes\n", fs->files[i].name, fs->files[i].size);
    }
}

void simulateFileSystem() {
    FileSystem fs;
    initialize(&fs);

    createFile(&fs, "example.txt", 150);
    createFile(&fs, "test.txt", 200);
    createFile(&fs, "photo.jpg", 1024);
    listFiles(&fs);

    deleteFile(&fs, "example.txt");
    listFiles(&fs);
    
    createFile(&fs, "document.pdf", 500);
    createFile(&fs, "notes.txt", 300);
    listFiles(&fs);

    deleteFile(&fs, "nonexistent.txt");
    deleteFile(&fs, "test.txt");
    listFiles(&fs);
    
    for (int i = 0; i < 10; i++) {
        char filename[30];
        snprintf(filename, sizeof(filename), "file%d.txt", i);
        createFile(&fs, filename, i * 100);
    }
    
    listFiles(&fs);
}

int main() {
    simulateFileSystem();
    return 0;
}