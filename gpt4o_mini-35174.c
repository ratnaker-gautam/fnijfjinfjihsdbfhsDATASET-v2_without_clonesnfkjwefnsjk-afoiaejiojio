//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int size;
} File;

typedef struct {
    File *files[MAX_FILES];
    int file_count;
} FileSystem;

// Function declarations
void initFileSystem(FileSystem *fs);
void createFile(FileSystem *fs, const char *name, const char *content);
void readFile(FileSystem *fs, const char *name);
void deleteFile(FileSystem *fs, const char *name);
void listFiles(FileSystem *fs);
void freeFileSystem(FileSystem *fs);

// Main program
int main() {
    FileSystem fs;
    initFileSystem(&fs);

    int choice;
    char filename[MAX_FILENAME];
    char content[MAX_CONTENT];

    while (1) {
        printf("\n--- File System Simulation ---\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Delete File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                printf("Enter content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                createFile(&fs, filename, content);
                break;
            case 2:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                readFile(&fs, filename);
                break;
            case 3:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                deleteFile(&fs, filename);
                break;
            case 4:
                listFiles(&fs);
                break;
            case 5:
                freeFileSystem(&fs);
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option, please try again!\n");
        }
    }
}

// Function to initialize the file system
void initFileSystem(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i] = NULL;
    }
}

// Function to create a new file
void createFile(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: File system is full!\n");
        return;
    }
    
    File *new_file = (File *)malloc(sizeof(File));
    if (new_file == NULL) {
        printf("Error: Unable to allocate memory for new file!\n");
        return;
    }

    strncpy(new_file->name, name, MAX_FILENAME);
    strncpy(new_file->content, content, MAX_CONTENT);
    new_file->size = strlen(content);

    fs->files[fs->file_count++] = new_file;
    printf("File '%s' created successfully!\n", name);
}

// Function to read a file
void readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            printf("Reading file '%s':\n", name);
            printf("Content: %s\n", fs->files[i]->content);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", name);
}

// Function to delete a file
void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            free(fs->files[i]);
            fs->files[i] = fs->files[fs->file_count - 1]; // Swap with the last file
            fs->files[fs->file_count - 1] = NULL; // Set last file to NULL
            fs->file_count--;
            printf("File '%s' deleted successfully!\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", name);
}

// Function to list all files
void listFiles(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }

    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (Size: %d bytes)\n", fs->files[i]->name, fs->files[i]->size);
    }
}

// Function to free the file system
void freeFileSystem(FileSystem *fs) {
    for (int i = 0; i < fs->file_count; i++) {
        free(fs->files[i]);
    }
}