//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 256

typedef struct File {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int isActive; // Flag to check if the file is active
} File;

typedef struct FileSystem {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

// Function to initialize the file system
void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].isActive = 0;
    }
}

// Function to create a new file
void createFile(FileSystem *fs, const char *filename) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Error: File '%s' already exists.\n", filename);
            return;
        }
    }
    strcpy(fs->files[fs->fileCount].name, filename);
    fs->files[fs->fileCount].isActive = 1;
    fs->files[fs->fileCount].content[0] = '\0'; // Initialize empty content
    fs->fileCount++;
    printf("File '%s' created successfully.\n", filename);
}

// Function to delete a file
void deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].isActive = 0; // Mark as inactive
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

// Function to write to a file
void writeFile(FileSystem *fs, const char *filename, const char *content) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            strncpy(fs->files[i].content, content, MAX_FILE_CONTENT_LENGTH - 1);
            fs->files[i].content[MAX_FILE_CONTENT_LENGTH - 1] = '\0'; // Ensure null termination
            printf("Content written to file '%s'.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

// Function to read from a file
void readFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            if (fs->files[i].isActive) {
                printf("Contents of file '%s': %s\n", filename, fs->files[i].content);
            } else {
                printf("Error: File '%s' has been deleted.\n", filename);
            }
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

// Function to list all files
void listFiles(FileSystem *fs) {
    printf("Listing of files:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].isActive) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    
    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];

    while (1) {
        printf("\nSimple File System Simulation\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Write to File\n");
        printf("4. Read from File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Strip newline
                createFile(&fs, filename);
                break;
            case 2:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Strip newline
                deleteFile(&fs, filename);
                break;
            case 3:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Strip newline
                printf("Enter content: ");
                fgets(content, MAX_FILE_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Strip newline
                writeFile(&fs, filename, content);
                break;
            case 4:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Strip newline
                readFile(&fs, filename);
                break;
            case 5:
                listFiles(&fs);
                break;
            case 6:
                printf("Exiting the file system simulation.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}