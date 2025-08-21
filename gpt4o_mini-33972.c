//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define BUFFER_SIZE 1024

// Structure to represent a file in the file system
typedef struct File {
    char name[FILENAME_LENGTH];
    char content[BUFFER_SIZE];
    int size;
} File;

// Structure to represent a simple file system
typedef struct FileSystem {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

// Function declarations
void initFileSystem(FileSystem *fs);
void createFile(FileSystem *fs);
void readFile(FileSystem *fs);
void writeFile(FileSystem *fs);
void deleteFile(FileSystem *fs);
void listFiles(FileSystem *fs);
void cleanup(FileSystem *fs);

int main() {
    FileSystem fs;
    initFileSystem(&fs);

    int choice;
    do {
        printf("\nSimple File System Simulator\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Write File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                createFile(&fs);
                break;
            case 2:
                readFile(&fs);
                break;
            case 3:
                writeFile(&fs);
                break;
            case 4:
                deleteFile(&fs);
                break;
            case 5:
                listFiles(&fs);
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    cleanup(&fs);
    return 0;
}

void initFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
}

void createFile(FileSystem *fs) {
    if (fs->fileCount >= MAX_FILES) {
        printf("File system is full! Cannot create more files.\n");
        return;
    }

    File *file = &fs->files[fs->fileCount];
    printf("Enter file name: ");
    fgets(file->name, FILENAME_LENGTH, stdin);
    file->name[strcspn(file->name, "\n")] = 0; // Remove newline character
    file->content[0] = '\0'; // Initialize content as empty
    file->size = 0;

    fs->fileCount++;
    printf("File '%s' created successfully.\n", file->name);
}

void readFile(FileSystem *fs) {
    char filename[FILENAME_LENGTH];
    printf("Enter the file name to read: ");
    fgets(filename, FILENAME_LENGTH, stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline character

    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Contents of '%s':\n%s\n", fs->files[i].name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found!\n", filename);
}

void writeFile(FileSystem *fs) {
    char filename[FILENAME_LENGTH];
    char data[BUFFER_SIZE];
    printf("Enter the file name to write: ");
    fgets(filename, FILENAME_LENGTH, stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline character

    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Enter data to write to '%s': ", fs->files[i].name);
            fgets(data, BUFFER_SIZE, stdin);
            strncat(fs->files[i].content, data, BUFFER_SIZE - fs->files[i].size - 1);
            fs->files[i].size += strlen(data);
            printf("Data written to '%s' successfully.\n", fs->files[i].name);
            return;
        }
    }
    printf("File '%s' not found!\n", filename);
}

void deleteFile(FileSystem *fs) {
    char filename[FILENAME_LENGTH];
    printf("Enter the file name to delete: ");
    fgets(filename, FILENAME_LENGTH, stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline character

    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            // Shift files
            for (int j = i; j < fs->fileCount - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->fileCount--;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("File '%s' not found!\n", filename);
}

void listFiles(FileSystem *fs) {
    if (fs->fileCount == 0) {
        printf("No files in the system.\n");
        return;
    }

    printf("Files in the system:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        printf("- %s\n", fs->files[i].name);
    }
}

void cleanup(FileSystem *fs) {
    // Cleanup can be used for any dynamic memory cleanup, if needed
    printf("Cleanup done. System shutting down.\n");
}