//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50

typedef struct File {
    char name[FILENAME_LENGTH];
    int size; // size in bytes
    char content[1024];
} File;

typedef struct FileSystem {
    File *files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i] = NULL;
    }
}

void createFile(FileSystem *fs, const char *name, const char *content) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached!\n");
        return;
    }
    
    File *newFile = (File *)malloc(sizeof(File));
    strcpy(newFile->name, name);
    newFile->size = strlen(content);
    strcpy(newFile->content, content);

    fs->files[fs->fileCount++] = newFile;
    printf("File \"%s\" created successfully!\n", name);
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            free(fs->files[i]);
            fs->files[i] = fs->files[fs->fileCount - 1]; // Move last file to current position
            fs->fileCount--;
            printf("File \"%s\" deleted successfully!\n", name);
            return;
        }
    }
    printf("Error: File \"%s\" not found!\n", name);
}

void readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            printf("Contents of file \"%s\":\n%s\n", name, fs->files[i]->content);
            return;
        }
    }
    printf("Error: File \"%s\" not found!\n", name);
}

void listFiles(FileSystem *fs) {
    if (fs->fileCount == 0) {
        printf("No files in the file system.\n");
        return;
    }
    printf("Files in the file system:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        printf(" - %s (%d bytes)\n", fs->files[i]->name, fs->files[i]->size);
    }
}

void freeFileSystem(FileSystem *fs) {
    for (int i = 0; i < fs->fileCount; i++) {
        free(fs->files[i]);
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    while (1) {
        printf("\nFile System Menu:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Read File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        
        int choice;
        scanf("%d", &choice);
        getchar(); // Consume newline character left in buffer

        if (choice == 1) {
            char name[FILENAME_LENGTH];
            char content[1024];

            printf("Enter file name: ");
            fgets(name, FILENAME_LENGTH, stdin);
            name[strcspn(name, "\n")] = 0; // Remove newline character

            printf("Enter file content: ");
            fgets(content, sizeof(content), stdin);
            content[strcspn(content, "\n")] = 0; // Remove newline character

            createFile(&fs, name, content);
        } else if (choice == 2) {
            char name[FILENAME_LENGTH];
            printf("Enter file name to delete: ");
            fgets(name, FILENAME_LENGTH, stdin);
            name[strcspn(name, "\n")] = 0; // Remove newline character

            deleteFile(&fs, name);
        } else if (choice == 3) {
            char name[FILENAME_LENGTH];
            printf("Enter file name to read: ");
            fgets(name, FILENAME_LENGTH, stdin);
            name[strcspn(name, "\n")] = 0; // Remove newline character

            readFile(&fs, name);
        } else if (choice == 4) {
            listFiles(&fs);
        } else if (choice == 5) {
            printf("Exiting the file system simulation. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }

    freeFileSystem(&fs);
    return 0;
}