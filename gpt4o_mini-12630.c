//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
}

int createFile(FileSystem *fs, const char *filename) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached!\n");
        return -1;
    }
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Error: File with this name already exists!\n");
            return -1;
        }
    }
    strcpy(fs->files[fs->fileCount].name, filename);
    strcpy(fs->files[fs->fileCount].content, ""); // Initialize with empty content
    fs->fileCount++;
    printf("File '%s' created successfully.\n", filename);
    return 0;
}

int writeFile(FileSystem *fs, const char *filename, const char *content) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            strncpy(fs->files[i].content, content, MAX_CONTENT_LENGTH - 1);
            fs->files[i].content[MAX_CONTENT_LENGTH - 1] = '\0'; // Null-terminate
            printf("Content written to file '%s'.\n", filename);
            return 0;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
    return -1;
}

int readFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Content of file '%s': %s\n", filename, fs->files[i].content);
            return 0;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
    return -1;
}

int deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            // Shift files left to remove the deleted file
            for (int j = i; j < fs->fileCount - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->fileCount--;
            printf("File '%s' deleted successfully.\n", filename);
            return 0;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
    return -1;
}

void listFiles(FileSystem *fs) {
    if (fs->fileCount == 0) {
        printf("No files in the system.\n");
    } else {
        printf("List of files:\n");
        for (int i = 0; i < fs->fileCount; i++) {
            printf(" - %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    while (1) {
        printf("\nFile System Menu:\n");
        printf("1. Create File\n");
        printf("2. Write File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                createFile(&fs, filename);
                break;
            case 2:
                printf("Enter filename to write to: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                printf("Enter content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                writeFile(&fs, filename, content);
                break;
            case 3:
                printf("Enter filename to read from: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                readFile(&fs, filename);
                break;
            case 4:
                printf("Enter filename to delete: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                deleteFile(&fs, filename);
                break;
            case 5:
                listFiles(&fs);
                break;
            case 6:
                printf("Exiting the file system simulation.\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}