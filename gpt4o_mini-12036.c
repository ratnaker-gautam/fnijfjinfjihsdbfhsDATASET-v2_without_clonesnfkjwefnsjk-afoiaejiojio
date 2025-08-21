//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_PATH_LENGTH 100

typedef struct File {
    char name[50];
} File;

typedef struct Directory {
    char name[50];
    File files[MAX_FILES];
    int fileCount;
} Directory;

Directory root;

void initializeRoot() {
    strcpy(root.name, "root");
    root.fileCount = 0;
}

void createFile(char *name) {
    if (root.fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }
    strcpy(root.files[root.fileCount].name, name);
    root.fileCount++;
    printf("File '%s' created.\n", name);
}

void deleteFile(char *name) {
    for (int i = 0; i < root.fileCount; i++) {
        if (strcmp(root.files[i].name, name) == 0) {
            for (int j = i; j < root.fileCount - 1; j++) {
                root.files[j] = root.files[j + 1];
            }
            root.fileCount--;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void listFiles() {
    printf("Listing files in directory '%s':\n", root.name);
    for (int i = 0; i < root.fileCount; i++) {
        printf("- %s\n", root.files[i].name);
    }
    if (root.fileCount == 0) {
        printf("No files found.\n");
    }
}

void showMenu() {
    printf("\n--- Simple File System Simulation ---\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. List Files\n");
    printf("4. Exit\n");
}

int main() {
    initializeRoot();
    int choice;
    char filename[50];

    do {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name to create: ");
                scanf("%s", filename);
                createFile(filename);
                break;
            case 2:
                printf("Enter file name to delete: ");
                scanf("%s", filename);
                deleteFile(filename);
                break;
            case 3:
                listFiles();
                break;
            case 4:
                printf("Exiting the file system simulation.\n");
                break;
            default:
                printf("Invalid choice. Please enter a valid option.\n");
        }
    } while (choice != 4);

    return 0;
}