//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 30
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int isFile;
} File;

typedef struct {
    char name[MAX_FILENAME];
    File files[MAX_FILES];
    int fileCount;
} Directory;

void initDirectory(Directory *dir, const char *name) {
    strcpy(dir->name, name);
    dir->fileCount = 0;
}

void createFile(Directory *dir, const char *fileName) {
    if (dir->fileCount < MAX_FILES) {
        File *newFile = &dir->files[dir->fileCount++];
        strcpy(newFile->name, fileName);
        newFile->isFile = 1;
        strcpy(newFile->content, "This is the initial content of the file.");
        printf("File '%s' created successfully in directory '%s'.\n", fileName, dir->name);
    } else {
        printf("Error: Directory '%s' is full!\n", dir->name);
    }
}

void listFiles(Directory *dir) {
    printf("Listing files in directory '%s':\n", dir->name);
    for (int i = 0; i < dir->fileCount; i++) {
        printf(" - %s\n", dir->files[i].name);
    }
}

void readFileContent(Directory *dir, const char *fileName) {
    for (int i = 0; i < dir->fileCount; i++) {
        if (strcmp(dir->files[i].name, fileName) == 0) {
            printf("Content of file '%s':\n", fileName);
            printf("%s\n", dir->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found in directory '%s'.\n", fileName, dir->name);
}

void peacefulMenu() {
    printf("\n*** Welcome to the Peaceful File System Simulation ***\n");
    printf("1. Create File\n");
    printf("2. List Files\n");
    printf("3. Read File\n");
    printf("4. Exit\n");
}

int main() {
    Directory myDirectory;
    initDirectory(&myDirectory, "SereneDirectory");

    int choice;
    char fileName[MAX_FILENAME];

    do {
        peacefulMenu();
        printf("Please enter your choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name to create: ");
                scanf("%s", fileName);
                createFile(&myDirectory, fileName);
                break;
            case 2:
                listFiles(&myDirectory);
                break;
            case 3:
                printf("Enter file name to read: ");
                scanf("%s", fileName);
                readFileContent(&myDirectory, fileName);
                break;
            case 4:
                printf("Thank you for using the Peaceful File System Simulation. Goodbye!\n");
                break;
            default:
                printf("Error: Please choose a valid option (1-4).\n");
                break;
        }
    } while (choice != 4);

    return 0;
}