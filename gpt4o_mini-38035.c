//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 50
#define MAX_FILENAME 100
#define MAX_DATA 1024

typedef struct File {
    char name[MAX_FILENAME];
    char data[MAX_DATA];
    int size;
    int isOpen;
} File;

typedef struct FileSystem {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->file_count = 0;
}

int createFile(FileSystem *fs, const char *filename) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return -1;
    }

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Error: File already exists.\n");
            return -1;
        }
    }

    File newFile;
    strcpy(newFile.name, filename);
    newFile.size = 0;
    newFile.isOpen = 0;
    fs->files[fs->file_count++] = newFile;

    printf("File '%s' created successfully.\n", filename);
    return 0;
}

int openFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            if (fs->files[i].isOpen) {
                printf("Error: File '%s' is already open.\n", filename);
                return -1;
            }
            fs->files[i].isOpen = 1;
            printf("File '%s' opened successfully.\n", filename);
            return i; // return the index of the opened file
        }
    }
    printf("Error: File '%s' not found.\n", filename);
    return -1;
}

int writeFile(FileSystem *fs, int fileIndex, const char *data) {
    if (fileIndex < 0 || fileIndex >= fs->file_count || !fs->files[fileIndex].isOpen) {
        printf("Error: Invalid file index or file not open.\n");
        return -1;
    }

    if (fs->files[fileIndex].size + strlen(data) >= MAX_DATA) {
        printf("Error: Not enough space to write data.\n");
        return -1;
    }

    strcat(fs->files[fileIndex].data, data);
    fs->files[fileIndex].size += strlen(data);
    printf("Data written to file '%s' successfully.\n", fs->files[fileIndex].name);
    return 0;
}

int readFile(FileSystem *fs, int fileIndex) {
    if (fileIndex < 0 || fileIndex >= fs->file_count || !fs->files[fileIndex].isOpen) {
        printf("Error: Invalid file index or file not open.\n");
        return -1;
    }

    printf("Contents of file '%s':\n", fs->files[fileIndex].name);
    printf("%s\n", fs->files[fileIndex].data);
    return 0;
}

void closeFile(FileSystem *fs, int fileIndex) {
    if (fileIndex < 0 || fileIndex >= fs->file_count) {
        printf("Error: Invalid file index.\n");
        return;
    }

    fs->files[fileIndex].isOpen = 0;
    printf("File '%s' closed successfully.\n", fs->files[fileIndex].name);
}

void deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            if (fs->files[i].isOpen) {
                printf("Error: Close the file '%s' before deleting.\n", filename);
                return;
            }

            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    createFile(&fs, "file1.txt");
    createFile(&fs, "file2.txt");

    int fileIdx = openFile(&fs, "file1.txt");
    if (fileIdx >= 0) {
        writeFile(&fs, fileIdx, "Hello World\n");
        readFile(&fs, fileIdx);
        closeFile(&fs, fileIdx);
    }

    fileIdx = openFile(&fs, "file2.txt");
    if (fileIdx >= 0) {
        writeFile(&fs, fileIdx, "This is file2 content!\n");
        readFile(&fs, fileIdx);
        closeFile(&fs, fileIdx);
    }

    deleteFile(&fs, "file1.txt");
    deleteFile(&fs, "file2.txt");

    return 0;
}