//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define DATA_SIZE 1024

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char data[DATA_SIZE];
    int size;
} File;

typedef struct {
    File* files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem* fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i] = NULL;
    }
}

File* createFile(const char* name, const char* data) {
    File* newFile = (File*)malloc(sizeof(File));
    strncpy(newFile->name, name, MAX_FILENAME_LENGTH - 1);
    newFile->name[MAX_FILENAME_LENGTH - 1] = '\0';
    strncpy(newFile->data, data, DATA_SIZE - 1);
    newFile->data[DATA_SIZE - 1] = '\0';
    newFile->size = strlen(newFile->data);
    return newFile;
}

void addFileToFileSystem(FileSystem* fs, File* file) {
    if (fs->file_count < MAX_FILES) {
        fs->files[fs->file_count++] = file;
        printf("File '%s' added successfully.\n", file->name);
    } else {
        printf("File system is full. Cannot add file '%s'.\n", file->name);
        free(file);
    }
}

void displayFiles(FileSystem* fs) {
    if (fs->file_count == 0) {
        printf("No files in the file system.\n");
    } else {
        printf("Files in the file system:\n");
        for (int i = 0; i < fs->file_count; i++) {
            printf("-> %s (Size: %d bytes)\n", fs->files[i]->name, fs->files[i]->size);
        }
    }
}

File* findFile(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            return fs->files[i];
        }
    }
    return NULL;
}

void readFile(File* file) {
    if (file != NULL) {
        printf("Reading file '%s':\n%s\n", file->name, file->data);
    } else {
        printf("File not found.\n");
    }
}

void deleteFile(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            free(fs->files[i]);
            fs->files[i] = fs->files[--fs->file_count];
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found in the file system.\n", name);
}

void clearFileSystem(FileSystem* fs) {
    for (int i = 0; i < fs->file_count; i++) {
        free(fs->files[i]);
    }
    fs->file_count = 0;
    printf("File system cleared.\n");
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    printf("Welcome to the Simple File System Simulation!\n");

    while (1) {
        int choice;
        char filename[MAX_FILENAME_LENGTH];
        char data[DATA_SIZE];

        printf("\nMenu:\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Display Files\n");
        printf("4. Delete File\n");
        printf("5. Clear File System\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter filename: ");
                scanf("%s", filename);
                printf("Enter file data: ");
                scanf(" %[^\n]", data);  // Read string with spaces
                addFileToFileSystem(&fs, createFile(filename, data));
                break;
            case 2:
                printf("Enter filename to read: ");
                scanf("%s", filename);
                readFile(findFile(&fs, filename));
                break;
            case 3:
                displayFiles(&fs);
                break;
            case 4:
                printf("Enter filename to delete: ");
                scanf("%s", filename);
                deleteFile(&fs, filename);
                break;
            case 5:
                clearFileSystem(&fs);
                break;
            case 6:
                clearFileSystem(&fs);
                printf("Exiting the file system simulation.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}