//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50

typedef struct {
    char name[MAX_FILENAME];
    int size; // size in KB
} File;

typedef struct {
    char name[MAX_FILENAME];
    File files[MAX_FILES];
    int fileCount;
} Directory;

typedef struct {
    Directory directories[MAX_FILES];
    int dirCount;
} FileSystem;

void initFileSystem(FileSystem *fs) {
    fs->dirCount = 0;
}

void createDirectory(FileSystem *fs, const char *name) {
    if (fs->dirCount < MAX_FILES) {
        strcpy(fs->directories[fs->dirCount].name, name);
        fs->directories[fs->dirCount].fileCount = 0;
        fs->dirCount++;
        printf("Directory '%s' created successfully!\n", name);
    } else {
        printf("Directory limit reached! Can't create more directories.\n");
    }
}

void createFile(Directory *dir, const char *name, int size) {
    if (dir->fileCount < MAX_FILES) {
        strcpy(dir->files[dir->fileCount].name, name);
        dir->files[dir->fileCount].size = size;
        dir->fileCount++;
        printf("File '%s' of size %dKB created in directory '%s'!\n", 
               name, size, dir->name);
    } else {
        printf("File limit reached in directory '%s'! Can't create more files.\n", dir->name);
    }
}

void listFiles(const Directory *dir) {
    if (dir->fileCount == 0) {
        printf("The directory '%s' is empty.\n", dir->name);
    } else {
        printf("Listing files in directory '%s':\n", dir->name);
        for (int i = 0; i < dir->fileCount; i++) {
            printf("  - %s (%dKB)\n", dir->files[i].name, dir->files[i].size);
        }
    }
}

void listDirectories(const FileSystem *fs) {
    if (fs->dirCount == 0) {
        printf("No directories available.\n");
    } else {
        printf("Available directories:\n");
        for (int i = 0; i < fs->dirCount; i++) {
            printf("  - %s\n", fs->directories[i].name);
        }
    }
}

Directory* findDirectory(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->dirCount; i++) {
        if (strcmp(fs->directories[i].name, name) == 0) {
            return &fs->directories[i];
        }
    }
    printf("Directory '%s' not found!\n", name);
    return NULL;
}

int main() {
    FileSystem fs;
    initFileSystem(&fs);
    
    int choice;
    char dirName[MAX_FILENAME], fileName[MAX_FILENAME];
    int fileSize;

    while (1) {
        printf("\n=== Happy File System Simulator ===\n");
        printf("1. Create Directory\n");
        printf("2. Create File\n");
        printf("3. List Files in Directory\n");
        printf("4. List All Directories\n");
        printf("5. Exit\n");
        printf("Please choose an option (1-5): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter directory name: ");
                scanf("%s", dirName);
                createDirectory(&fs, dirName);
                break;
            case 2:
                printf("Enter directory name to create file in: ");
                scanf("%s", dirName);
                Directory *dir = findDirectory(&fs, dirName);
                if (dir != NULL) {
                    printf("Enter file name: ");
                    scanf("%s", fileName);
                    printf("Enter file size (in KB): ");
                    scanf("%d", &fileSize);
                    createFile(dir, fileName, fileSize);
                }
                break;
            case 3:
                printf("Enter directory name to list files: ");
                scanf("%s", dirName);
                Directory *listDir = findDirectory(&fs, dirName);
                if (listDir != NULL) {
                    listFiles(listDir);
                }
                break;
            case 4:
                listDirectories(&fs);
                break;
            case 5:
                printf("Exiting Happy File System Simulator! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select again.\n");
        }
    }

    return 0;
}