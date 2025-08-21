//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 500

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initFileSystem(FileSystem *fs) {
    fs->file_count = 0;
    printf("File system initialized!\n");
}

void createFile(FileSystem *fs, const char *filename, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }
    
    strcpy(fs->files[fs->file_count].name, filename);
    strncpy(fs->files[fs->file_count].content, content, MAX_CONTENT);
    fs->files[fs->file_count].size = strlen(content);
    fs->file_count++;
    
    printf("File '%s' created with size %d bytes.\n", filename, fs->files[fs->file_count - 1].name, fs->files[fs->file_count - 1].size);
}

void readFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Reading file '%s':\n", filename);
            printf("%s\n", fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void listFiles(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the file system.\n");
        return;
    }

    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    initFileSystem(&fs);

    int choice;
    char filename[MAX_FILENAME], content[MAX_CONTENT];

    while (1) {
        printf("\n--- Simple File System Simulation ---\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Delete File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume newline character after choice

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline

                printf("Enter file content: ");
                fgets(content, MAX_CONTENT, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                createFile(&fs, filename, content);
                break;

            case 2:
                printf("Enter file name to read: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline

                readFile(&fs, filename);
                break;

            case 3:
                printf("Enter file name to delete: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline

                deleteFile(&fs, filename);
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