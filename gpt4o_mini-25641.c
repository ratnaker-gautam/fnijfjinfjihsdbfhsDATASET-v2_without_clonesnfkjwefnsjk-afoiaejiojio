//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50

typedef struct {
    char name[FILE_NAME_LENGTH];
    int size; // Size in bytes
    int isDeleted; // 0 if not deleted, 1 if deleted
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].isDeleted = 0;
    }
}

void createFile(FileSystem *fs, const char *name, int size) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && fs->files[i].isDeleted == 0) {
            printf("Error: File '%s' already exists.\n", name);
            return;
        }
    }
    strcpy(fs->files[fs->fileCount].name, name);
    fs->files[fs->fileCount].size = size;
    fs->files[fs->fileCount].isDeleted = 0;
    fs->fileCount++;
    printf("File '%s' created with size %d bytes.\n", name, size);
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && fs->files[i].isDeleted == 0) {
            fs->files[i].isDeleted = 1;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void listFiles(const FileSystem *fs) {
    printf("Listing files:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].isDeleted == 0) {
            printf(" - %s (Size: %d bytes)\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

void freeSpace(FileSystem *fs) {
    printf("Freeing up space...\n");
    int newCount = 0;
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].isDeleted == 0) {
            fs->files[newCount++] = fs->files[i];
        }
    }
    fs->fileCount = newCount;
    printf("Space freed. Current file count: %d\n", fs->fileCount);
}

void commandLoop(FileSystem *fs) {
    char command[100], name[FILE_NAME_LENGTH];
    int size;

    while (1) {
        printf("Enter command (create, delete, list, free, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "create") == 0) {
            printf("Enter file name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0; // Remove newline
            printf("Enter file size (in bytes): ");
            scanf("%d", &size);
            getchar(); // Consume newline after size input
            createFile(fs, name, size);
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter file name to delete: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0; // Remove newline
            deleteFile(fs, name);
        } else if (strcmp(command, "list") == 0) {
            listFiles(fs);
        } else if (strcmp(command, "free") == 0) {
            freeSpace(fs);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid command.\n");
        }
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);
    commandLoop(&fs);
    return 0;
}