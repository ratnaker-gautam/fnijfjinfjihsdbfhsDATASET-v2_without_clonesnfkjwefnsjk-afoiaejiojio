//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int isEmpty;
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].isEmpty = 1; // Mark all as empty
    }
}

void createFile(FileSystem *fs, const char *filename) {
    if (fs->fileCount >= MAX_FILES) {
        printf("File system is full. Cannot create more files.\n");
        return;
    }
    for(int i = 0; i < fs->fileCount; i++) {
        if(strcmp(fs->files[i].name, filename) == 0) {
            printf("Error: File %s already exists.\n", filename);
            return;
        }
    }

    strcpy(fs->files[fs->fileCount].name, filename);
    fs->files[fs->fileCount].isEmpty = 0;
    fs->fileCount++;
    printf("File %s created successfully.\n", filename);
}

void writeFile(FileSystem *fs, const char *filename, const char *content) {
    for(int i = 0; i < fs->fileCount; i++) {
        if(strcmp(fs->files[i].name, filename) == 0) {
            if(strlen(content) >= FILE_CONTENT_LENGTH) {
                printf("Error: Content too long for file %s.\n", filename);
                return;
            }
            strcpy(fs->files[i].content, content);
            printf("Content written to file %s successfully.\n", filename);
            return;
        }
    }
    printf("Error: File %s not found.\n", filename);
}

void readFile(FileSystem *fs, const char *filename) {
    for(int i = 0; i < fs->fileCount; i++) {
        if(strcmp(fs->files[i].name, filename) == 0) {
            if (fs->files[i].isEmpty) {
                printf("File %s is empty.\n", filename);
            } else {
                printf("Content of file %s: %s\n", filename, fs->files[i].content);
            }
            return;
        }
    }
    printf("Error: File %s not found.\n", filename);
}

void deleteFile(FileSystem *fs, const char *filename) {
    for(int i = 0; i < fs->fileCount; i++) {
        if(strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].isEmpty = 1;
            printf("File %s deleted successfully.\n", filename);
            // Optionally, shift files
            for (int j = i; j < fs->fileCount - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->fileCount--;
            return;
        }
    }
    printf("Error: File %s not found.\n", filename);
}

void listFiles(FileSystem *fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        printf("- %s\n", fs->files[i].name);
    }
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);
    
    int choice;
    char filename[MAX_FILENAME_LENGTH], content[FILE_CONTENT_LENGTH];
    
    do {
        printf("File System Menu:\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch(choice) {
            case 1:
                printf("Enter filename to create: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                createFile(&fs, filename);
                break;
            case 2:
                printf("Enter filename to write to: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0;
                printf("Enter content: ");
                fgets(content, FILE_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0;
                writeFile(&fs, filename, content);
                break;
            case 3:
                printf("Enter filename to read: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0;
                readFile(&fs, filename);
                break;
            case 4:
                printf("Enter filename to delete: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0;
                deleteFile(&fs, filename);
                break;
            case 5:
                listFiles(&fs);
                break;
            case 6:
                printf("Exiting the file system simulation.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}