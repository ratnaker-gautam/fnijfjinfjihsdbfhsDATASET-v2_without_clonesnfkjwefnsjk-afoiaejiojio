//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50
#define CONTENT_LENGTH 256

typedef struct {
    char name[FILE_NAME_LENGTH];
    char content[CONTENT_LENGTH];
    time_t creation_time;
    time_t last_modified_time;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->file_count = 0;
}

void createFile(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached!\n");
        return;
    }
    File *new_file = &(fs->files[fs->file_count]);
    strncpy(new_file->name, name, FILE_NAME_LENGTH - 1);
    strncpy(new_file->content, content, CONTENT_LENGTH - 1);
    new_file->creation_time = time(NULL);
    new_file->last_modified_time = new_file->creation_time;
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void listFiles(FileSystem *fs) {
    printf("Listing all files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("%d: %s (Created: %s, Last Modified: %s)\n", 
            i + 1, 
            fs->files[i].name, 
            ctime(&(fs->files[i].creation_time)), 
            ctime(&(fs->files[i].last_modified_time)));
    }
}

void readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Reading file '%s':\n%s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", name);
}

void updateFile(FileSystem *fs, const char *name, const char *new_content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].content, new_content, CONTENT_LENGTH - 1);
            fs->files[i].last_modified_time = time(NULL);
            printf("File '%s' updated successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", name);
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", name);
}

void showMenu() {
    printf("\n--- Simple File System Menu ---\n");
    printf("1. Create File\n");
    printf("2. List Files\n");
    printf("3. Read File\n");
    printf("4. Update File\n");
    printf("5. Delete File\n");
    printf("0. Exit\n");
    printf("--- Please choose an option: ");
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    int choice;
    char name[FILE_NAME_LENGTH];
    char content[CONTENT_LENGTH];

    while (1) {
        showMenu();
        scanf("%d", &choice);
        getchar();  // Clear the newline character from the input buffer

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(name, FILE_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                printf("Enter file content: ");
                fgets(content, CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                createFile(&fs, name, content);
                break;
            case 2:
                listFiles(&fs);
                break;
            case 3:
                printf("Enter file name to read: ");
                fgets(name, FILE_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                readFile(&fs, name);
                break;
            case 4:
                printf("Enter file name to update: ");
                fgets(name, FILE_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                printf("Enter new content: ");
                fgets(content, CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                updateFile(&fs, name, content);
                break;
            case 5:
                printf("Enter file name to delete: ");
                fgets(name, FILE_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                deleteFile(&fs, name);
                break;
            case 0:
                printf("Exiting the file system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}