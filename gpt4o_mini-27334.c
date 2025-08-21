//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 255

typedef struct {
    char name[FILENAME_LENGTH];
    int size;
    char content[1024]; // Arbitrary content size
} File;

typedef struct {
    File* files[MAX_FILES];
    int fileCount;
} Directory;

void initializeDirectory(Directory* dir) {
    dir->fileCount = 0;
    for (int i = 0; i < MAX_FILES; ++i) {
        dir->files[i] = NULL;
    }
}

void createFile(Directory* dir, const char* name, const char* content) {
    if (dir->fileCount >= MAX_FILES) {
        printf("Maximum file limit reached. Cannot create new file.\n");
        return;
    }
    
    File* newFile = (File*)malloc(sizeof(File));
    strncpy(newFile->name, name, FILENAME_LENGTH);
    strncpy(newFile->content, content, sizeof(newFile->content));
    newFile->size = strlen(content);
    dir->files[dir->fileCount++] = newFile;

    printf("File '%s' created successfully.\n", name);
}

void deleteFile(Directory* dir, const char* name) {
    for (int i = 0; i < dir->fileCount; ++i) {
        if (strcmp(dir->files[i]->name, name) == 0) {
            free(dir->files[i]); // Free the memory
            dir->files[i] = dir->files[--dir->fileCount]; // Replace with last file
            dir->files[dir->fileCount] = NULL; // Nullify last file
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void displayFiles(Directory* dir) {
    if (dir->fileCount == 0) {
        printf("No files in the directory.\n");
        return;
    }
    
    printf("Files in the directory:\n");
    for (int i = 0; i < dir->fileCount; ++i) {
        printf("Name: %s, Size: %d bytes\n", dir->files[i]->name, dir->files[i]->size);
    }
}

void readFile(Directory* dir, const char* name) {
    for (int i = 0; i < dir->fileCount; ++i) {
        if (strcmp(dir->files[i]->name, name) == 0) {
            printf("Contents of '%s':\n%s\n", name, dir->files[i]->content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void freeDirectory(Directory* dir) {
    for (int i = 0; i < dir->fileCount; ++i) {
        free(dir->files[i]);
    }
    dir->fileCount = 0;
}

int main() {
    Directory myDir;
    initializeDirectory(&myDir);

    createFile(&myDir, "file1.txt", "Hello, this is the content of file1.");
    createFile(&myDir, "file2.txt", "This is some lovely content in file2.");
    createFile(&myDir, "notes.txt", "Remember to review the meeting notes.");

    displayFiles(&myDir);
    
    readFile(&myDir, "file1.txt");
    
    deleteFile(&myDir, "file2.txt");
    displayFiles(&myDir);
    
    readFile(&myDir, "file2.txt"); // Try to read deleted file

    freeDirectory(&myDir); // Clean up allocated memory
    return 0;
}