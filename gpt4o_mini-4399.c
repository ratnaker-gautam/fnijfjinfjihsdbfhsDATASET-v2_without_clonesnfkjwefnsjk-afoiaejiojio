//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50
#define FILE_CONTENT_LENGTH 255

typedef struct {
    char name[FILE_NAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
} File;

typedef struct {
    File *files[MAX_FILES];
    int fileCount;
} Directory;

void initializeDirectory(Directory *dir) {
    dir->fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        dir->files[i] = NULL;
    }
}

void createFile(Directory *dir, const char *name, const char *content) {
    if (dir->fileCount >= MAX_FILES) {
        printf("Maximum file limit reached. Cannot create more files.\n");
        return;
    }
    File *newFile = (File *)malloc(sizeof(File));
    strncpy(newFile->name, name, FILE_NAME_LENGTH);
    strncpy(newFile->content, content, FILE_CONTENT_LENGTH);
    dir->files[dir->fileCount++] = newFile;
    printf("File '%s' created successfully.\n", name);
}

void readFile(Directory *dir, const char *name) {
    for (int i = 0; i < dir->fileCount; i++) {
        if (strcmp(dir->files[i]->name, name) == 0) {
            printf("Reading file '%s':\n%s\n", name, dir->files[i]->content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void updateFile(Directory *dir, const char *name, const char *newContent) {
    for (int i = 0; i < dir->fileCount; i++) {
        if (strcmp(dir->files[i]->name, name) == 0) {
            strncpy(dir->files[i]->content, newContent, FILE_CONTENT_LENGTH);
            printf("File '%s' updated successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void deleteFile(Directory *dir, const char *name) {
    for (int i = 0; i < dir->fileCount; i++) {
        if (strcmp(dir->files[i]->name, name) == 0) {
            free(dir->files[i]);
            dir->files[i] = dir->files[--dir->fileCount];
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void listFiles(Directory *dir) {
    if (dir->fileCount == 0) {
        printf("No files available in the directory.\n");
        return;
    }
    printf("Files in the directory:\n");
    for (int i = 0; i < dir->fileCount; i++) {
        printf("- %s\n", dir->files[i]->name);
    }
}

void freeDirectory(Directory *dir) {
    for (int i = 0; i < dir->fileCount; i++) {
        free(dir->files[i]);
    }
}

int main() {
    Directory dir;
    initializeDirectory(&dir);
    
    int choice;
    char fileName[FILE_NAME_LENGTH];
    char fileContent[FILE_CONTENT_LENGTH];

    while (1) {
        printf("\n--- Simple File System Simulation ---\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Update File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(fileName, FILE_NAME_LENGTH, stdin);
                strtok(fileName, "\n"); // Remove newline
                printf("Enter file content: ");
                fgets(fileContent, FILE_CONTENT_LENGTH, stdin);
                strtok(fileContent, "\n"); // Remove newline
                createFile(&dir, fileName, fileContent);
                break;
            case 2:
                printf("Enter file name to read: ");
                fgets(fileName, FILE_NAME_LENGTH, stdin);
                strtok(fileName, "\n"); // Remove newline
                readFile(&dir, fileName);
                break;
            case 3:
                printf("Enter file name to update: ");
                fgets(fileName, FILE_NAME_LENGTH, stdin);
                strtok(fileName, "\n"); // Remove newline
                printf("Enter new content: ");
                fgets(fileContent, FILE_CONTENT_LENGTH, stdin);
                strtok(fileContent, "\n"); // Remove newline
                updateFile(&dir, fileName, fileContent);
                break;
            case 4:
                printf("Enter file name to delete: ");
                fgets(fileName, FILE_NAME_LENGTH, stdin);
                strtok(fileName, "\n"); // Remove newline
                deleteFile(&dir, fileName);
                break;
            case 5:
                listFiles(&dir);
                break;
            case 6:
                freeDirectory(&dir);
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}