//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 50
#define CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];
    int isActive;
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].isActive = 0;
    }
    printf("🌟 File system initialized! 🌟\n");
}

void listFiles(FileSystem *fs) {
    printf("📁 Listing Files:\n");
    if (fs->fileCount == 0) {
        printf("No files in the file system.\n");
        return;
    }
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].isActive) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

void createFile(FileSystem *fs, const char *name) {
    if (fs->fileCount >= MAX_FILES) {
        printf("😢 Maximum file limit reached!\n");
        return;
    }
    if (strlen(name) >= FILENAME_LENGTH) {
        printf("🚫 Filename too long!\n");
        return;
    }
    strcpy(fs->files[fs->fileCount].name, name);
    fs->files[fs->fileCount].isActive = 1;
    fs->files[fs->fileCount].content[0] = '\0';
    fs->fileCount++;
    printf("🎉 File '%s' created successfully!\n", name);
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].isActive && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].isActive = 0;
            printf("🗑️ File '%s' deleted successfully!\n", name);
            return;
        }
    }
    printf("🚫 No such file found!\n");
}

void writeFile(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].isActive && strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].content, content, CONTENT_LENGTH - 1);
            fs->files[i].content[CONTENT_LENGTH - 1] = '\0'; // Ensure null termination
            printf("🖊️ Content written to '%s'!\n", name);
            return;
        }
    }
    printf("🚫 No such file found to write!\n");
}

void readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].isActive && strcmp(fs->files[i].name, name) == 0) {
            printf("📖 Reading '%s': %s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("🚫 No such file found to read!\n");
}

void displayMenu() {
    printf("\n🌟 Welcome to the File System Simulation! 🌟\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. Write to File\n");
    printf("4. Read File\n");
    printf("5. List Files\n");
    printf("6. Exit\n");
    printf("Choose an option (1-6): ");
}

int main() {
    FileSystem fs;
    initFileSystem(&fs);
    
    while (1) {
        displayMenu();
        int choice;
        scanf("%d", &choice);
        getchar(); // To consume leftover newline character

        if (choice == 1) {
            char filename[FILENAME_LENGTH];
            printf("Enter filename: ");
            fgets(filename, FILENAME_LENGTH, stdin);
            filename[strcspn(filename, "\n")] = 0;  // Remove newline
            createFile(&fs, filename);
        } else if (choice == 2) {
            char filename[FILENAME_LENGTH];
            printf("Enter filename to delete: ");
            fgets(filename, FILENAME_LENGTH, stdin);
            filename[strcspn(filename, "\n")] = 0;  // Remove newline
            deleteFile(&fs, filename);
        } else if (choice == 3) {
            char filename[FILENAME_LENGTH], content[CONTENT_LENGTH];
            printf("Enter filename to write to: ");
            fgets(filename, FILENAME_LENGTH, stdin);
            filename[strcspn(filename, "\n")] = 0;  // Remove newline
            printf("Enter content: ");
            fgets(content, CONTENT_LENGTH, stdin);
            content[strcspn(content, "\n")] = 0;  // Remove newline
            writeFile(&fs, filename, content);
        } else if (choice == 4) {
            char filename[FILENAME_LENGTH];
            printf("Enter filename to read: ");
            fgets(filename, FILENAME_LENGTH, stdin);
            filename[strcspn(filename, "\n")] = 0;  // Remove newline
            readFile(&fs, filename);
        } else if (choice == 5) {
            listFiles(&fs);
        } else if (choice == 6) {
            printf("👋 Exiting the file system simulation. Goodbye!\n");
            break;
        } else {
            printf("🚫 Invalid option, please try again!\n");
        }
    }

    return 0;
}