//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_active;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_active = 0;
    }
}

void createFile(FileSystem *fs, const char *filename) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: File limit reached!\n");
        return;
    }
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Error: File %s already exists!\n", filename);
            return;
        }
    }
    strcpy(fs->files[fs->file_count].name, filename);
    fs->files[fs->file_count].is_active = 1;
    fs->file_count++;
    printf("File %s created successfully!\n", filename);
}

void deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_active = 0;
            printf("File %s deleted successfully!\n", filename);
            return;
        }
    }
    printf("Error: File %s not found!\n", filename);
}

void writeFile(FileSystem *fs, const char *filename, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            strncpy(fs->files[i].content, content, FILE_CONTENT_LENGTH);
            fs->files[i].content[FILE_CONTENT_LENGTH - 1] = '\0'; // Ensure null termination
            printf("Content written to %s successfully!\n", filename);
            return;
        }
    }
    printf("Error: File %s not found!\n", filename);
}

void readFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            if (fs->files[i].is_active) {
                printf("Content of %s:\n%s\n", filename, fs->files[i].content);
                return;
            } else {
                printf("Error: File %s is deleted!\n", filename);
                return;
            }
        }
    }
    printf("Error: File %s not found!\n", filename);
}

void listFiles(FileSystem *fs) {
    printf("Current Files in File System:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_active) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    char command[100];
    char filename[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];

    while (1) {
        printf("\nFile System Menu:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Write to File\n");
        printf("4. Read from File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        fgets(command, sizeof(command), stdin);
        int choice = atoi(command);

        switch (choice) {
            case 1:
                printf("Enter filename to create: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                createFile(&fs, filename);
                break;
            case 2:
                printf("Enter filename to delete: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;
                deleteFile(&fs, filename);
                break;
            case 3:
                printf("Enter filename to write to: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;
                printf("Enter content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0;
                writeFile(&fs, filename, content);
                break;
            case 4:
                printf("Enter filename to read from: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;
                readFile(&fs, filename);
                break;
            case 5:
                listFiles(&fs);
                break;
            case 6:
                printf("Exiting the File System simulation. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}