//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILES 100
#define MAX_FILENAME 100

typedef struct {
    char name[MAX_FILENAME];
    int size;
    char data[1024]; // Simple file storage, max 1024 bytes
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->count = 0;
}

bool createFile(FileSystem *fs, const char *name) {
    if (fs->count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return false;
    }
    
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Error: File '%s' already exists.\n", name);
            return false;
        }
    }
    
    strcpy(fs->files[fs->count].name, name);
    fs->files[fs->count].size = 0;
    fs->files[fs->count].data[0] = '\0'; // Initialize with empty data
    fs->count++;
    printf("File '%s' created successfully.\n", name);
    return true;
}

bool deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->count--;
            printf("File '%s' deleted successfully.\n", name);
            return true;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return false;
}

bool writeFile(FileSystem *fs, const char *name, const char *data) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].data, data, sizeof(fs->files[i].data) - 1);
            fs->files[i].data[sizeof(fs->files[i].data) - 1] = '\0'; // Ensure null-termination
            fs->files[i].size = strlen(fs->files[i].data);
            printf("Data written to file '%s'.\n", name);
            return true;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return false;
}

bool readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Contents of file '%s':\n%s\n", name, fs->files[i].data);
            return true;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return false;
}

void listFiles(FileSystem *fs) {
    if (fs->count == 0) {
        printf("No files found in the system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->count; i++) {
        printf("- %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    
    int choice;
    char filename[MAX_FILENAME];
    char data[1024];

    while (true) {
        printf("\nFile System Simulation Menu:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Write to File\n");
        printf("4. Read from File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from buffer

        switch (choice) {
            case 1:
                printf("Enter filename to create: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                createFile(&fs, filename);
                break;
            case 2:
                printf("Enter filename to delete: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                deleteFile(&fs, filename);
                break;
            case 3:
                printf("Enter filename to write to: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                printf("Enter data to write: ");
                fgets(data, 1024, stdin);
                data[strcspn(data, "\n")] = 0; // Remove newline
                writeFile(&fs, filename, data);
                break;
            case 4:
                printf("Enter filename to read from: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                readFile(&fs, filename);
                break;
            case 5:
                listFiles(&fs);
                break;
            case 6:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}