//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->file_count = 0;
}

void createFile(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("😱 Oh no! File limit reached!\n");
        return;
    }
    
    strcpy(fs->files[fs->file_count].name, name);
    strncpy(fs->files[fs->file_count].content, content, FILE_CONTENT_LENGTH - 1);
    fs->files[fs->file_count].content[FILE_CONTENT_LENGTH - 1] = '\0'; // Ensure null-termination
    fs->file_count++;
    printf("📄 File '%s' created successfully! Content: %s\n", name, content);
}

void deleteFile(FileSystem *fs, const char *name) {
    int found = 0;
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            found = 1;
            
            // Shift files down to fill the gap
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("🗑️ File '%s' deleted successfully!\n", name);
            break;
        }
    }
    if (!found) {
        printf("🚫 File '%s' not found!\n", name);
    }
}

void listFiles(const FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("📁 No files in the system. Feels empty! 😢\n");
    } else {
        printf("📂 Listing Files:\n");
        for (int i = 0; i < fs->file_count; i++) {
            printf("  - %s: %s\n", fs->files[i].name, fs->files[i].content);
        }
    }
}

void accessFile(const FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("📖 Accessing '%s':\nContent: %s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("🚫 Can't find the file '%s'! Where did it go?😱\n", name);
}

int main() {
    FileSystem myFileSystem;
    initializeFileSystem(&myFileSystem);

    createFile(&myFileSystem, "file1.txt", "Hello World!");
    createFile(&myFileSystem, "file2.txt", "This is a test file.");
    createFile(&myFileSystem, "file3.txt", "Another file for simulation.");

    listFiles(&myFileSystem);
    
    accessFile(&myFileSystem, "file2.txt");

    deleteFile(&myFileSystem, "file1.txt");
    deleteFile(&myFileSystem, "file4.txt"); // Trying to delete a non-existent file

    listFiles(&myFileSystem);
    
    accessFile(&myFileSystem, "file3.txt");

    createFile(&myFileSystem, "file4.txt", "Surprise! A brand new file!");
    listFiles(&myFileSystem);

    return 0;
}