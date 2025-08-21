//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50

typedef struct {
    char name[FILENAME_LENGTH];
    int size; // in bytes
    int isDirectory; // 1 for directory, 0 for file
} File;

typedef struct {
    char name[FILENAME_LENGTH];
    File files[MAX_FILES];
    int fileCount;
} Directory;

Directory root;

void initRootDirectory() {
    strcpy(root.name, "root");
    root.fileCount = 0;
}

int createFile(char *name, int size, int isDirectory) {
    if (root.fileCount >= MAX_FILES) {
        printf("Error: Cannot create file. Maximum file limit reached.\n");
        return -1;
    }

    if (strlen(name) >= FILENAME_LENGTH) {
        printf("Error: Filename too long.\n");
        return -1;
    }

    if (size < 0) {
        printf("Error: File size cannot be negative.\n");
        return -1;
    }

    strcpy(root.files[root.fileCount].name, name);
    root.files[root.fileCount].size = size;
    root.files[root.fileCount].isDirectory = isDirectory;
    root.fileCount++;

    printf("File created: %s, Size: %d bytes, %s\n", name, size, isDirectory ? "Directory" : "File");
    return 0;
}

void listFiles() {
    if (root.fileCount == 0) {
        printf("No files in the directory.\n");
        return;
    }

    printf("Listing files in directory: %s\n", root.name);
    for (int i = 0; i < root.fileCount; i++) {
        printf("%s (%d bytes) - %s\n", root.files[i].name, root.files[i].size, root.files[i].isDirectory ? "Directory" : "File");
    }
}

int deleteFile(char *name) {
    for (int i = 0; i < root.fileCount; i++) {
        if (strcmp(root.files[i].name, name) == 0) {
            // Shift files to the left to fill the gap
            for (int j = i; j < root.fileCount - 1; j++) {
                root.files[j] = root.files[j + 1];
            }
            root.fileCount--;
            printf("File deleted: %s\n", name);
            return 0;
        }
    }
    printf("Error: File not found: %s\n", name);
    return -1;
}

void simulateFileSystem() {
    initRootDirectory();
    int choice;
    char name[FILENAME_LENGTH];
    int size;
    
    do {
        printf("\nFile System Simulation Menu:\n");
        printf("1. Create File\n");
        printf("2. List Files\n");
        printf("3. Delete File\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", name);
                printf("Enter file size (in bytes): ");
                scanf("%d", &size);
                printf("Is this a directory? (1 for Yes, 0 for No): ");
                int isDirectory;
                scanf("%d", &isDirectory);
                createFile(name, size, isDirectory);
                break;
            case 2:
                listFiles();
                break;
            case 3:
                printf("Enter file name to delete: ");
                scanf("%s", name);
                deleteFile(name);
                break;
            case 4:
                printf("Exiting the file system simulation.\n");
                break;
            default:
                printf("Error: Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 4);
}

int main() {
    simulateFileSystem();
    return 0;
}