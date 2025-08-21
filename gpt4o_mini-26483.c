//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem* fs) {
    fs->file_count = 0;
}

int createFile(FileSystem* fs, const char* name, const char* content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return -1; // Indicate failure
    }
    strcpy(fs->files[fs->file_count].name, name);
    strcpy(fs->files[fs->file_count].content, content);
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
    return 0; // Indicate success
}

void listFiles(const FileSystem* fs) {
    if (fs->file_count == 0) {
        printf("No files available in the file system.\n");
        return;
    }
    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("- %s\n", fs->files[i].name);
    }
}

const char* readFile(const FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            return fs->files[i].content;
        }
    }
    return NULL; // File not found
}

int deleteFile(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            // Shift files down to fill the deleted file's space
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return 0; // Indicate success
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1; // Indicate failure
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    
    int choice;
    char filename[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];

    while (1) {
        printf("\n--- Simple File System Simulation ---\n");
        printf("1. Create file\n");
        printf("2. List files\n");
        printf("3. Read file\n");
        printf("4. Delete file\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(filename, FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                printf("Enter file content: ");
                fgets(content, CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline
                createFile(&fs, filename, content);
                break;

            case 2:
                listFiles(&fs);
                break;

            case 3:
                printf("Enter file name to read: ");
                fgets(filename, FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                const char* fileContent = readFile(&fs, filename);
                if (fileContent) {
                    printf("Content of '%s': %s\n", filename, fileContent);
                } else {
                    printf("Error: File '%s' not found.\n", filename);
                }
                break;

            case 4:
                printf("Enter file name to delete: ");
                fgets(filename, FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                deleteFile(&fs, filename);
                break;

            case 5:
                printf("Exiting the file system simulation.\n");
                exit(0);
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0; // Just for safety, though we never get here
}