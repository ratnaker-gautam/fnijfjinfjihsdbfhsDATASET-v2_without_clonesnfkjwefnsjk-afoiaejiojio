//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50

typedef struct {
    char name[FILE_NAME_LENGTH];
    int isActive;  // 1 for active, 0 for deleted
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} FileSystem;

void initFileSystem(FileSystem* fs) {
    fs->count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].isActive = 0; // Mark all files as inactive
    }
}

void createFile(FileSystem* fs, const char* name) {
    if (fs->count < MAX_FILES) {
        strcpy(fs->files[fs->count].name, name);
        fs->files[fs->count].isActive = 1; // File is now active
        fs->count++;
        printf("File '%s' created.\n", name);
    } else {
        printf("Error: Cannot create more files. Limit reached.\n");
    }
}

void deleteFile(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->count; i++) {
        if (fs->files[i].isActive && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].isActive = 0; // Mark file as deleted
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void listFiles(FileSystem* fs) {
    printf("Listing Files:\n");
    for (int i = 0; i < fs->count; i++) {
        if (fs->files[i].isActive) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

void printMenu() {
    printf("\nVirtual File System Menu:\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. List Files\n");
    printf("4. Exit\n");
}

int main() {
    FileSystem fs;
    initFileSystem(&fs);
    
    int choice;
    char fileName[FILE_NAME_LENGTH];

    while (1) {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline
        
        switch (choice) {
            case 1:
                printf("Enter file name to create: ");
                fgets(fileName, FILE_NAME_LENGTH, stdin);
                fileName[strcspn(fileName, "\n")] = 0; // Remove newline
                createFile(&fs, fileName);
                break;
            case 2:
                printf("Enter file name to delete: ");
                fgets(fileName, FILE_NAME_LENGTH, stdin);
                fileName[strcspn(fileName, "\n")] = 0; // Remove newline
                deleteFile(&fs, fileName);
                break;
            case 3:
                listFiles(&fs);
                break;
            case 4:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}