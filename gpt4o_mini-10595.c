//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define MAX_FILES 100

typedef struct {
    char name[50];
    int deleted; // 1 for deleted, 0 for active
    char content[BUFFER_SIZE];
} File;

File fileSystem[MAX_FILES];
int fileCount = 0;

void createFile(const char *name, const char *content) {
    if (fileCount >= MAX_FILES) {
        printf("Error: File system is full! Can't create more files!\n");
        return;
    }
    strncpy(fileSystem[fileCount].name, name, sizeof(fileSystem[fileCount].name) - 1);
    fileSystem[fileCount].deleted = 0;
    strncpy(fileSystem[fileCount].content, content, BUFFER_SIZE - 1);
    fileCount++;
}

void deleteFile(const char *name) {
    for (int i = 0; i < fileCount; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            fileSystem[i].deleted = 1; // Marking file as deleted
            printf("Oops! File '%s' has been deleted!\n", name);
            return;
        }
    }
    printf("Surprise! File '%s' not found to delete!\n", name);
}

void recoverFile(const char *name) {
    for (int i = 0; i < fileCount; i++) {
        if (strcmp(fileSystem[i].name, name) == 0 && fileSystem[i].deleted) {
            fileSystem[i].deleted = 0; // Recovering file
            printf("Yay! File '%s' has been successfully recovered!\n", name);
            return;
        }
    }
    printf("Oh no! File '%s' cannot be recovered! It was never deleted or does not exist!\n", name);
}

void listFiles() {
    printf("Current Files in the System:\n");
    for (int i = 0; i < fileCount; i++) {
        if (!fileSystem[i].deleted) {
            printf("  - %s (Active)\n", fileSystem[i].name);
        } else {
            printf("  - %s (Deleted)\n", fileSystem[i].name);
        }
    }
    if (fileCount == 0) {
        printf("Surprise! No files in the system!\n");
    }
}

int main() {
    printf("Welcome to the Magical Data Recovery Tool!\n");

    // Creating some files for demonstration
    createFile("data1.txt", "This is the content of data1.");
    createFile("data2.txt", "Magic happens in data2.");
    createFile("sample.txt", "Sample content here!");
    
    // Listing files
    listFiles();
    
    // Deleting a file
    deleteFile("data1.txt");
    
    // Listing files again
    listFiles();

    // Attempting to recover a deleted file
    recoverFile("data1.txt");
    
    // Listing files again
    listFiles();
    
    // Trying to recover a non-deleted file
    recoverFile("data2.txt");
    
    // Attempting to delete a non-existent file
    deleteFile("non_existent.txt");
    
    // Attempting to recover a non-existent file
    recoverFile("non_existent.txt");
    
    // Final listing of files
    listFiles();
    
    printf("Thank you for using our Magical Tool! Have a splendid day!\n");
    
    return 0;
}