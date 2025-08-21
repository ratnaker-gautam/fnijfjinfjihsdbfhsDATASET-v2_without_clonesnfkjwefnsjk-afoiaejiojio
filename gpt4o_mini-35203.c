//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int isDeleted;
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

FileSystem fs;

// Function Declarations
void initializeFileSystem();
void createFile(const char *filename, const char *content);
void deleteFile(const char *filename);
void readFile(const char *filename);
void listFiles();
void paranoidMode();
void clearScreen();

// Entry point of the program
int main() {
    initializeFileSystem();
    paranoidMode();
    return 0;
}

// Function to initialize the FileSystem
void initializeFileSystem() {
    fs.fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs.files[i].isDeleted = 0;
    }
}

// Function to create a new file
void createFile(const char *filename, const char *content) {
    if (fs.fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached!\n");
        return;
    }
    // Check if the file already exists
    for (int i = 0; i < fs.fileCount; i++) {
        if (strcmp(fs.files[i].filename, filename) == 0 && !fs.files[i].isDeleted) {
            printf("Error: File '%s' already exists!\n", filename);
            return;
        }
    }
    // Create new file
    strcpy(fs.files[fs.fileCount].filename, filename);
    strcpy(fs.files[fs.fileCount].content, content);
    fs.files[fs.fileCount].isDeleted = 0;
    fs.fileCount++;
    printf("File '%s' created successfully!\n", filename);
}

// Function to delete a file
void deleteFile(const char *filename) {
    // Search for the file
    for (int i = 0; i < fs.fileCount; i++) {
        if (strcmp(fs.files[i].filename, filename) == 0 && !fs.files[i].isDeleted) {
            fs.files[i].isDeleted = 1;
            printf("File '%s' deleted successfully!\n", filename);
            return;
        }
    }
    printf("Error: File '%s' does not exist!\n", filename);
}

// Function to read a file
void readFile(const char *filename) {
    // Search for the file
    for (int i = 0; i < fs.fileCount; i++) {
        if (strcmp(fs.files[i].filename, filename) == 0 && !fs.files[i].isDeleted) {
            printf("Contents of '%s':\n%s\n", filename, fs.files[i].content);
            return;
        }
    }
    printf("Error: File '%s' does not exist or has been deleted!\n", filename);
}

// Function to list all files in the file system
void listFiles() {
    printf("Listing all files:\n");
    for (int i = 0; i < fs.fileCount; i++) {
        if (!fs.files[i].isDeleted) {
            printf(" - %s\n", fs.files[i].filename);
        }
    }
}

// Paranoid mode: Clear screen and provide options
void paranoidMode() {
    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    do {
        clearScreen();
        printf("=== Paranoid File System ===\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Read File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume newline character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                printf("Enter content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                createFile(filename, content);
                break;

            case 2:
                printf("Enter filename to delete: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                deleteFile(filename);
                break;

            case 3:
                printf("Enter filename to read: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                readFile(filename);
                break;

            case 4:
                listFiles();
                break;

            case 5:
                printf("Exiting paranoid mode...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
        // Prevent too fast looping
        printf("Press Enter to continue...\n");
        getchar();
    } while (choice != 5);
}

// Function to clear the console screen
void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear the screen
}