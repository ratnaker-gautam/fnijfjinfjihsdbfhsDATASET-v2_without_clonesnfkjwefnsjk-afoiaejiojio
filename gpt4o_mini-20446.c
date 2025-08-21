//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50

typedef struct {
    char name[FILENAME_LENGTH];
    int size; // Size in bytes
    char content[256]; // Placeholder for the file content
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} FileSystem;

// Initialize the file system
void initFileSystem(FileSystem *fs) {
    fs->count = 0;
}

// Create a new file
void createFile(FileSystem *fs, const char *name, const char *content) {
    if (fs->count >= MAX_FILES) {
        printf("File system is full, cannot create more files.\n");
        return;
    }
    strcpy(fs->files[fs->count].name, name);
    strcpy(fs->files[fs->count].content, content);
    fs->files[fs->count].size = strlen(content);
    fs->count++;
    printf("File '%s' created successfully!\n", name);
}

// Delete a file
void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->count--;
            printf("File '%s' deleted successfully!\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

// List all files in the file system
void listFiles(const FileSystem *fs) {
    if (fs->count == 0) {
        printf("No files in the file system.\n");
        return;
    }
    printf("Files in the file system:\n");
    for (int i = 0; i < fs->count; i++) {
        printf(" - %s (size: %d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

// Main program
int main() {
    FileSystem fs;
    initFileSystem(&fs);
    
    int choice;
    char filename[FILENAME_LENGTH];
    char content[256];

    do {
        printf("\n--- File System Simulation ---\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. List Files\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        getchar(); // Consume newline left by scanf

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                printf("Enter file content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                createFile(&fs, filename, content);
                break;
            case 2:
                printf("Enter file name to delete: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                deleteFile(&fs, filename);
                break;
            case 3:
                listFiles(&fs);
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}