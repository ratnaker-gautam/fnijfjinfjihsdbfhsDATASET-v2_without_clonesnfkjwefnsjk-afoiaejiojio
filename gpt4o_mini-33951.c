//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} FileSystem;

void initFileSystem(FileSystem *fs) {
    fs->count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0; // Mark all files as unused
    }
}

void createFile(FileSystem *fs, const char *name, const char *content) {
    if (fs->count >= MAX_FILES) {
        printf("File system is full, cannot create more files.\n");
        return;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (!fs->files[i].is_used) {
            strncpy(fs->files[i].name, name, FILENAME_LENGTH);
            strncpy(fs->files[i].content, content, FILE_CONTENT_LENGTH);
            fs->files[i].is_used = 1; // Mark the file as used
            fs->count++;
            printf("File '%s' created.\n", name);
            return;
        }
    }
}

void readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            printf("Reading file '%s':\n", name);
            printf("%s\n", fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_used = 0; // Mark the file as unused
            fs->count--;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void listFiles(FileSystem *fs) {
    printf("List of files in the system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initFileSystem(&fs);
    
    int choice;
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];

    do {
        printf("\nFile System Simulation\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Delete File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Choose an option (1-5): ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline

                printf("Enter file content: ");
                fgets(content, FILE_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                createFile(&fs, name, content);
                break;
            case 2:
                printf("Enter file name to read: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline

                readFile(&fs, name);
                break;
            case 3:
                printf("Enter file name to delete: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline

                deleteFile(&fs, name);
                break;
            case 4:
                listFiles(&fs);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option, please choose again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}