//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 20

typedef struct {
    char name[FILENAME_LENGTH];
    int size;
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int total_files;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->total_files = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void createFile(FileSystem *fs, const char *name, int size) {
    if (fs->total_files >= MAX_FILES) {
        printf("File system is full!\n");
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used == 0) {
            strncpy(fs->files[i].name, name, FILENAME_LENGTH - 1);
            fs->files[i].name[FILENAME_LENGTH - 1] = '\0';
            fs->files[i].size = size;
            fs->files[i].is_used = 1;
            fs->total_files++;
            printf("File '%s' of size %d created successfully.\n", name, size);
            return;
        }
    }
}

void listFiles(const FileSystem *fs) {
    printf("\n=== Listing Files ===\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used) {
            printf("File Name: %s, Size: %d\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            printf("Deleting file '%s'\n", fs->files[i].name);
            fs->files[i].is_used = 0;
            fs->total_files--;
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void modifyFile(FileSystem *fs, const char *name, int new_size) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].size = new_size;
            printf("File '%s' modified to new size %d.\n", fs->files[i].name, new_size);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void findFile(const FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            printf("File '%s' found with size %d.\n", fs->files[i].name, fs->files[i].size);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void displayMenu() {
    printf("\n=== File System Menu ===\n");
    printf("1. Create File\n");
    printf("2. List Files\n");
    printf("3. Delete File\n");
    printf("4. Modify File\n");
    printf("5. Find File\n");
    printf("6. Exit\n");
    printf("========================\n");
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    int choice;
    char name[FILENAME_LENGTH];
    int size;

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", name);
                printf("Enter file size: ");
                scanf("%d", &size);
                createFile(&fs, name, size);
                break;
            case 2:
                listFiles(&fs);
                break;
            case 3:
                printf("Enter file name to delete: ");
                scanf("%s", name);
                deleteFile(&fs, name);
                break;
            case 4:
                printf("Enter file name to modify: ");
                scanf("%s", name);
                printf("Enter new file size: ");
                scanf("%d", &size);
                modifyFile(&fs, name, size);
                break;
            case 5:
                printf("Enter file name to find: ");
                scanf("%s", name);
                findFile(&fs, name);
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}