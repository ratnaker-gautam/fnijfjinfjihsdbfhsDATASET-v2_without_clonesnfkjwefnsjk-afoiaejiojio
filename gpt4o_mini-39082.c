//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50

typedef struct {
    char name[FILENAME_LENGTH];
    int exists;
} File;

File fileSystem[MAX_FILES];

void initializeFileSystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        fileSystem[i].exists = 0;
    }
}

void createFile(const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].exists == 0) {
            strncpy(fileSystem[i].name, filename, FILENAME_LENGTH);
            fileSystem[i].exists = 1;
            printf("File '%s' created.\n", filename);
            return;
        }
    }
    printf("Error: No space to create more files.\n");
}

void deleteFile(const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].exists && strcmp(fileSystem[i].name, filename) == 0) {
            fileSystem[i].exists = 0;
            printf("File '%s' deleted.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void listFiles() {
    int found = 0;
    printf("Files in the system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].exists) {
            printf(" - %s\n", fileSystem[i].name);
            found = 1;
        }
    }
    if (!found) {
        printf("No files found in the system.\n");
    }
}

void showMenu() {
    printf("\nFile System Simulation:\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. List Files\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    char filename[FILENAME_LENGTH];

    initializeFileSystem();

    while (1) {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter filename to create: ");
                scanf("%s", filename);
                createFile(filename);
                break;
            case 2:
                printf("Enter filename to delete: ");
                scanf("%s", filename);
                deleteFile(filename);
                break;
            case 3:
                listFiles();
                break;
            case 4:
                printf("Exiting the system...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}