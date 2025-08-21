//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILE_NAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_open;
} File;

typedef struct {
    File *files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i] = NULL;
    }
}

File* createFile(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("File limit reached! Cannot create more files.\n");
        return NULL;
    }
    File *newFile = (File *)malloc(sizeof(File));
    strncpy(newFile->name, name, FILE_NAME_LENGTH);
    newFile->content[0] = '\0'; // Initialize content as an empty string
    newFile->is_open = 0; // File is initially closed

    fs->files[fs->file_count++] = newFile;
    printf("File '%s' created.\n", name);
    return newFile;
}

void writeFile(File *file, const char *content) {
    if (file->is_open) {
        strncpy(file->content, content, FILE_CONTENT_LENGTH);
        printf("Content written to file '%s'.\n", file->name);
    } else {
        printf("File '%s' is not open!\n", file->name);
    }
}

void readFile(File *file) {
    if (file->is_open) {
        printf("Content of file '%s': %s\n", file->name, file->content);
    } else {
        printf("File '%s' is not open!\n", file->name);
    }
}

void openFile(File *file) {
    if (!file->is_open) {
        file->is_open = 1;
        printf("File '%s' opened.\n", file->name);
    } else {
        printf("File '%s' is already open!\n", file->name);
    }
}

void closeFile(File *file) {
    if (file->is_open) {
        file->is_open = 0;
        printf("File '%s' closed.\n", file->name);
    } else {
        printf("File '%s' is already closed!\n", file->name);
    }
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i] != NULL && strcmp(fs->files[i]->name, name) == 0) {
            closeFile(fs->files[i]);
            free(fs->files[i]);
            fs->files[i] = NULL;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void listFiles(FileSystem *fs) {
    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i] != NULL) {
            printf("- %s\n", fs->files[i]->name);
        }
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    // Simulation of file system actions
    createFile(&fs, "file1.txt");
    createFile(&fs, "file2.txt");
    listFiles(&fs);

    File *file1 = fs.files[0];
    openFile(file1);
    writeFile(file1, "Hello, World!");
    readFile(file1);
    closeFile(file1);

    File *file2 = fs.files[1];
    openFile(file2);
    writeFile(file2, "Another file content.");
    readFile(file2);
    closeFile(file2);

    deleteFile(&fs, "file1.txt");
    listFiles(&fs);

    deleteFile(&fs, "file2.txt");
    listFiles(&fs);

    return 0;
}