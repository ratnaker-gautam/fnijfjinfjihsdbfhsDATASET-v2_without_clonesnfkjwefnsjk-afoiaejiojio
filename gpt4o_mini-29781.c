//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define NAME_SIZE 50
#define CONTENT_SIZE 1024

typedef struct {
    char name[NAME_SIZE];
    char content[CONTENT_SIZE];
    int occupied;
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} FileSystem;

// Function declarations
void initializeFileSystem(FileSystem *fs);
void createFile(FileSystem *fs, const char *name, const char *content);
void deleteFile(FileSystem *fs, const char *name);
void readFile(const FileSystem *fs, const char *name);
void listFiles(const FileSystem *fs);
int findFileIndex(const FileSystem *fs, const char *name);

// Main function
int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    int choice;
    char name[NAME_SIZE], content[CONTENT_SIZE];

    while (1) {
        printf("\n---File System Simulation---\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Read File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(name, NAME_SIZE, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline

                printf("Enter content: ");
                fgets(content, CONTENT_SIZE, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                createFile(&fs, name, content);
                break;
            case 2:
                printf("Enter filename to delete: ");
                fgets(name, NAME_SIZE, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline

                deleteFile(&fs, name);
                break;
            case 3:
                printf("Enter filename to read: ");
                fgets(name, NAME_SIZE, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline

                readFile(&fs, name);
                break;
            case 4:
                listFiles(&fs);
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Function definitions
void initializeFileSystem(FileSystem *fs) {
    fs->count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].occupied = 0;
    }
}

void createFile(FileSystem *fs, const char *name, const char *content) {
    if (fs->count >= MAX_FILES) {
        printf("File system is full. Cannot create new file.\n");
        return;
    }
    if (findFileIndex(fs, name) != -1) {
        printf("File with name '%s' already exists.\n", name);
        return;
    }

    strcpy(fs->files[fs->count].name, name);
    strcpy(fs->files[fs->count].content, content);
    fs->files[fs->count].occupied = 1;
    fs->count++;

    printf("File '%s' created successfully!\n", name);
}

void deleteFile(FileSystem *fs, const char *name) {
    int index = findFileIndex(fs, name);
    if (index != -1) {
        fs->files[index].occupied = 0;
        printf("File '%s' deleted successfully!\n", name);
    } else {
        printf("File '%s' not found.\n", name);
    }
}

void readFile(const FileSystem *fs, const char *name) {
    int index = findFileIndex(fs, name);
    if (index != -1) {
        printf("Contents of '%s':\n%s\n", name, fs->files[index].content);
    } else {
        printf("File '%s' not found.\n", name);
    }
}

void listFiles(const FileSystem *fs) {
    if (fs->count == 0) {
        printf("No files in the file system.\n");
        return;
    }
    printf("Files in the file system:\n");
    for (int i = 0; i < fs->count; i++) {
        if (fs->files[i].occupied) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int findFileIndex(const FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (fs->files[i].occupied && strcmp(fs->files[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Not found
}