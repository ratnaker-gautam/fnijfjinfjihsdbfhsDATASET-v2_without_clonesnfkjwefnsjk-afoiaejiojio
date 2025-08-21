//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 500

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
}

void createFile(FileSystem *fs) {
    if (fs->fileCount >= MAX_FILES) {
        printf("File system is full. Cannot create more files.\n");
        return;
    }
    
    File newFile;
    printf("Enter filename: ");
    scanf("%s", newFile.name);
    
    printf("Enter content (max 500 characters): ");
    getchar(); // clear newline character from input buffer
    fgets(newFile.content, MAX_CONTENT, stdin);
    
    // Remove newline character from content
    newFile.content[strcspn(newFile.content, "\n")] = 0; 
    
    fs->files[fs->fileCount] = newFile;
    fs->fileCount++;
    printf("File '%s' created successfully.\n", newFile.name);
}

void listFiles(FileSystem *fs) {
    printf("\nListing all files:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        printf("%d. %s\n", i + 1, fs->files[i].name);
    }
    printf("\n");
}

void readFile(FileSystem *fs) {
    char filename[MAX_FILENAME];
    printf("Enter filename to read: ");
    scanf("%s", filename);
    
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Content of '%s':\n%s\n", fs->files[i].name, fs->files[i].content);
            return;
        }
    }
    printf("File not found.\n");
}

void deleteFile(FileSystem *fs) {
    char filename[MAX_FILENAME];
    printf("Enter filename to delete: ");
    scanf("%s", filename);
    
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            for (int j = i; j < fs->fileCount - 1; j++) {
                fs->files[j] = fs->files[j + 1];  // Shift files left
            }
            fs->fileCount--;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    
    int choice;
    do {
        printf("\n--- Simple File System Simulation ---\n");
        printf("1. Create File\n");
        printf("2. List Files\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createFile(&fs);
                break;
            case 2:
                listFiles(&fs);
                break;
            case 3:
                readFile(&fs);
                break;
            case 4:
                deleteFile(&fs);
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 5);
    
    return 0;
}