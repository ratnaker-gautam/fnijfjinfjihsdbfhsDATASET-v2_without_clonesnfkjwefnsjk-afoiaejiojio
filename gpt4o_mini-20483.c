//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILE_NAME_LENGTH 50

typedef struct {
    char name[FILE_NAME_LENGTH];
    int size; // In bytes
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        strcpy(fs->files[i].name, "");
        fs->files[i].size = 0;
    }
}

void createFile(FileSystem *fs, const char *name, int size) {
    if (fs->count < MAX_FILES) {
        strcpy(fs->files[fs->count].name, name);
        fs->files[fs->count].size = size;
        fs->count++;
        printf("File created: %s of size %d bytes\n", name, size);
    } else {
        printf("File system full! Cannot create more files.\n");
    }
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->count--;
            printf("File deleted: %s\n", name);
            return;
        }
    }
    printf("File not found: %s\n", name);
}

void listFiles(const FileSystem *fs) {
    printf("\nList of files:\n");
    if (fs->count == 0) {
        printf("No files in the system.\n");
    } else {
        for (int i = 0; i < fs->count; i++) {
            printf("%d. %s (%d bytes)\n", i + 1, fs->files[i].name, fs->files[i].size);
        }
    }
}

void showMenu() {
    printf("\nFile System Menu:\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. List Files\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    int choice;
    char fileName[FILE_NAME_LENGTH];
    int fileSize;
    
    while (1) {
        showMenu();
        scanf("%d", &choice);
        getchar(); // Clear newline character from input buffer

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(fileName, FILE_NAME_LENGTH, stdin);
                fileName[strcspn(fileName, "\n")] = '\0'; // Remove newline character
                printf("Enter file size (in bytes): ");
                scanf("%d", &fileSize);
                createFile(&fs, fileName, fileSize);
                break;
            case 2:
                printf("Enter file name to delete: ");
                fgets(fileName, FILE_NAME_LENGTH, stdin);
                fileName[strcspn(fileName, "\n")] = '\0'; // Remove newline character
                deleteFile(&fs, fileName);
                break;
            case 3:
                listFiles(&fs);
                break;
            case 4:
                printf("Exiting file system simulation. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}