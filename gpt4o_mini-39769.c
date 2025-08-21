//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_NAME_LEN 50
#define BUFFER_SIZE 1024

typedef struct {
    char name[MAX_NAME_LEN];
    char content[BUFFER_SIZE];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
}

int createFile(FileSystem *fs, const char *name) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return -1;
    }
    strcpy(fs->files[fs->fileCount].name, name);
    fs->files[fs->fileCount].size = 0;
    fs->files[fs->fileCount].content[0] = '\0'; // Initialize content
    fs->fileCount++;
    printf("File '%s' created successfully.\n", name);
    return 0;
}

int writeFile(FileSystem *fs, const char *name, const char *data) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strcpy(fs->files[i].content, data);
            fs->files[i].size = strlen(data);
            printf("Data written to file '%s'.\n", name);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Contents of file '%s':\n%s\n", name, fs->files[i].content);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

void listFiles(FileSystem *fs) {
    if (fs->fileCount == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        printf("- %s (Size: %d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->fileCount - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->fileCount--;
            printf("File '%s' deleted successfully.\n", name);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    int choice;
    char name[MAX_NAME_LEN];
    char data[BUFFER_SIZE];

    while (1) {
        printf("\n=== Simple File System ===\n");
        printf("1. Create File\n");
        printf("2. Write File\n");
        printf("3. Read File\n");
        printf("4. List Files\n");
        printf("5. Delete File\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(name, MAX_NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline
                createFile(&fs, name);
                break;
            case 2:
                printf("Enter file name to write: ");
                fgets(name, MAX_NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline
                printf("Enter data to write: ");
                fgets(data, BUFFER_SIZE, stdin);
                data[strcspn(data, "\n")] = '\0'; // Remove newline
                writeFile(&fs, name, data);
                break;
            case 3:
                printf("Enter file name to read: ");
                fgets(name, MAX_NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline
                readFile(&fs, name);
                break;
            case 4:
                listFiles(&fs);
                break;
            case 5:
                printf("Enter file name to delete: ");
                fgets(name, MAX_NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline
                deleteFile(&fs, name);
                break;
            case 6:
                printf("Exiting the file system.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}