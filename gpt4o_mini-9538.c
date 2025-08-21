//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT_SIZE 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT_SIZE];
    int is_empty;
} File;

typedef struct {
    File files[MAX_FILES];
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_empty = 1; // Mark the file as empty
    }
}

void createFile(FileSystem *fs, const char *filename, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_empty) { // Check for an empty slot
            strncpy(fs->files[i].name, filename, MAX_FILENAME);
            strncpy(fs->files[i].content, content, MAX_CONTENT_SIZE);
            fs->files[i].is_empty = 0; // Mark the file as not empty
            printf("File '%s' created successfully.\n", filename);
            return;
        }
    }
    printf("Error: File system is full, cannot create file '%s'.\n", filename);
}

void readFile(const FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!fs->files[i].is_empty && strcmp(fs->files[i].name, filename) == 0) {
            printf("Reading file '%s':\n%s\n", filename, fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!fs->files[i].is_empty && strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_empty = 1; // Mark the file as empty
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found, cannot delete.\n", filename);
}

void listFiles(const FileSystem *fs) {
    printf("Listing files in the file system:\n");
    int found = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (!fs->files[i].is_empty) {
            printf(" - %s\n", fs->files[i].name);
            found = 1;
        }
    }
    if (!found) {
        printf("No files found.\n");
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    
    int choice;
    char filename[MAX_FILENAME];
    char content[MAX_CONTENT_SIZE];

    do {
        printf("\n--- Simple File System Simulation ---\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Delete File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", filename);
                printf("Enter file content: ");
                getchar(); // Clear newline from buffer
                fgets(content, MAX_CONTENT_SIZE, stdin);
                // Remove newline from content
                content[strcspn(content, "\n")] = 0; 
                createFile(&fs, filename, content);
                break;
            case 2:
                printf("Enter file name to read: ");
                scanf("%s", filename);
                readFile(&fs, filename);
                break;
            case 3:
                printf("Enter file name to delete: ");
                scanf("%s", filename);
                deleteFile(&fs, filename);
                break;
            case 4:
                listFiles(&fs);
                break;
            case 5:
                printf("Exiting program. Have a peaceful day!\n");
                break;
            default:
                printf("Invalid choice. Please choose again.\n");
        }
    } while (choice != 5);

    return 0;
}