//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 50
#define MAX_NAME_LEN 50
#define MAX_CONTENT_LEN 256

typedef struct File {
    char name[MAX_NAME_LEN];
    char content[MAX_CONTENT_LEN];
} File;

typedef struct Directory {
    char name[MAX_NAME_LEN];
    File files[MAX_FILES];
    int fileCount;
} Directory;

void createFile(Directory *dir, const char *name, const char *content) {
    if (dir->fileCount >= MAX_FILES) {
        printf("Directory is full! Cannot create more files.\n");
        return;
    }

    strcpy(dir->files[dir->fileCount].name, name);
    strcpy(dir->files[dir->fileCount].content, content);
    dir->fileCount++;
    printf("File '%s' created in directory '%s'.\n", name, dir->name);
}

void readFile(const Directory *dir, const char *name) {
    for (int i = 0; i < dir->fileCount; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("Reading file '%s':\n", name);
            printf("%s\n", dir->files[i].content);
            return;
        }
    }
    printf("File '%s' not found in directory '%s'.\n", name, dir->name);
}

void deleteFile(Directory *dir, const char *name) {
    for (int i = 0; i < dir->fileCount; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            // Shift remaining files to fill the gap
            for (int j = i; j < dir->fileCount - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->fileCount--;
            printf("File '%s' deleted from directory '%s'.\n", name, dir->name);
            return;
        }
    }
    printf("File '%s' not found in directory '%s'.\n", name, dir->name);
}

void listFiles(const Directory *dir) {
    printf("Files in directory '%s':\n", dir->name);
    for (int i = 0; i < dir->fileCount; i++) {
        printf(" - %s\n", dir->files[i].name);
    }
}

int main() {
    Directory myDir;
    strcpy(myDir.name, "MyImaginativeDir");
    myDir.fileCount = 0;

    // Simulating file operations
    createFile(&myDir, "story.txt", "Once upon a time in a land far away...");
    createFile(&myDir, "shopping_list.txt", "1. Apples\n2. Bread\n3. Milk");

    listFiles(&myDir);
    
    readFile(&myDir, "story.txt");
    readFile(&myDir, "notes.txt");

    deleteFile(&myDir, "shopping_list.txt");
    listFiles(&myDir);
    
    deleteFile(&myDir, "shopping_list.txt");
    
    createFile(&myDir, "poem.txt", "Roses are red,\nViolets are blue,\nCoded files are fun,\nAnd so are you!");
    
    listFiles(&myDir);
    readFile(&myDir, "poem.txt");

    return 0;
}