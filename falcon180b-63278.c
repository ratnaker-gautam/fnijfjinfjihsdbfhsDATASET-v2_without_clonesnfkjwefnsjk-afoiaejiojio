//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 100
#define MAX_FILES 100

// Define the structure of a file
typedef struct {
    char name[20];
    int size;
    char content[MAX_FILE_SIZE];
} File;

// Define the structure of the file system
typedef struct {
    int numFiles;
    File files[MAX_FILES];
} FileSystem;

// Initialize the file system
void initFS(FileSystem* fs) {
    fs->numFiles = 0;
    memset(fs->files, 0, sizeof(fs->files));
}

// Create a new file
void createFile(FileSystem* fs, char* name) {
    if (fs->numFiles >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }
    strcpy(fs->files[fs->numFiles].name, name);
    fs->files[fs->numFiles].size = 0;
    fs->numFiles++;
}

// Open an existing file
File* openFile(FileSystem* fs, char* name) {
    int i;
    for (i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            return &fs->files[i];
        }
    }
    printf("Error: File not found.\n");
    return NULL;
}

// Read the content of a file
void readFile(File* file, char* content) {
    if (file->size > MAX_FILE_SIZE) {
        printf("Error: File is too large to read.\n");
        return;
    }
    strcpy(content, file->content);
}

// Write to a file
void writeFile(File* file, char* content) {
    if (strlen(content) > MAX_FILE_SIZE) {
        printf("Error: File is too large to write.\n");
        return;
    }
    strcpy(file->content, content);
    file->size = strlen(content);
}

// Delete a file
void deleteFile(FileSystem* fs, char* name) {
    int i;
    for (i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            memset(&fs->files[i], 0, sizeof(fs->files[i]));
            fs->numFiles--;
            return;
        }
    }
    printf("Error: File not found.\n");
}

// List all files in the file system
void listFiles(FileSystem* fs) {
    int i;
    for (i = 0; i < fs->numFiles; i++) {
        printf("%s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    initFS(&fs);
    createFile(&fs, "test.txt");
    openFile(&fs, "test.txt");
    writeFile(openFile(&fs, "test.txt"), "Hello, world!");
    listFiles(&fs);
    readFile(openFile(&fs, "test.txt"), "content");
    printf("%s\n", "content");
    deleteFile(&fs, "test.txt");
    return 0;
}