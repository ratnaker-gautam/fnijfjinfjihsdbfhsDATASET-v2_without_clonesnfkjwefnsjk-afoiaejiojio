//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 30
#define MAX_FILESIZE 512

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILESIZE];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->file_count = 0;
}

int createFile(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("Maximum file limit reached. Cannot create more files.\n");
        return -1;
    }

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("File with this name already exists.\n");
            return -1;
        }
    }

    strcpy(fs->files[fs->file_count].name, name);
    fs->files[fs->file_count].size = 0;
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
    return 0;
}

int writeFile(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (strlen(content) + fs->files[i].size > MAX_FILESIZE) {
                printf("Not enough space in the file. Cannot write.\n");
                return -1;
            }
            strcpy(fs->files[i].content + fs->files[i].size, content);
            fs->files[i].size += strlen(content);
            printf("Written to file '%s' successfully.\n", name);
            return 0;
        }
    }
    printf("File '%s' not found.\n", name);
    return -1;
}

int readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Content of file '%s': %s\n", name, fs->files[i].content);
            return 0;
        }
    }
    printf("File '%s' not found.\n", name);
    return -1;
}

int deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return 0;
        }
    }
    printf("File '%s' not found.\n", name);
    return -1;
}

void listFiles(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("- %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_FILESIZE];

    while (1) {
        printf("\nFile System Simulation:\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from input buffer

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                createFile(&fs, filename);
                break;
            case 2:
                printf("Enter file name: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                printf("Enter content to write: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character
                writeFile(&fs, filename, content);
                break;
            case 3:
                printf("Enter file name: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                readFile(&fs, filename);
                break;
            case 4:
                printf("Enter file name: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                deleteFile(&fs, filename);
                break;
            case 5:
                listFiles(&fs);
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}