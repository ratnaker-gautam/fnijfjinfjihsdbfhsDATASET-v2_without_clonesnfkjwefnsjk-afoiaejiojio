//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define NAME_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    int size;
    char content[256];
} File;

typedef struct {
    char name[NAME_SIZE];
    File *files[MAX_FILES];
    int fileCount;
} Directory;

Directory root;

void initDirectory(Directory *dir, const char *name) {
    strncpy(dir->name, name, NAME_SIZE);
    dir->fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        dir->files[i] = NULL;
    }
}

File *createFile(const char *name, const char *content) {
    File *newFile = (File *)malloc(sizeof(File));
    strncpy(newFile->name, name, NAME_SIZE);
    newFile->size = strlen(content);
    strncpy(newFile->content, content, 256);
    return newFile;
}

void addFileToDirectory(Directory *dir, File *file) {
    if (dir->fileCount < MAX_FILES) {
        dir->files[dir->fileCount++] = file;
        printf("The file '%s' has been successfully added to directory '%s'.\n", file->name, dir->name);
    } else {
        printf("Cannot add more files. Directory '%s' is full.\n", dir->name);
    }
}

void listFiles(Directory *dir) {
    printf("Listing files in directory '%s':\n", dir->name);
    if (dir->fileCount == 0) {
        printf("No files found.\n");
    } else {
        for (int i = 0; i < dir->fileCount; i++) {
            printf(" - %s (%d bytes)\n", dir->files[i]->name, dir->files[i]->size);
        }
    }
}

void readFile(const char *name) {
    for (int i = 0; i < root.fileCount; i++) {
        if (strcmp(root.files[i]->name, name) == 0) {
            printf("Contents of file '%s':\n%s\n", name, root.files[i]->content);
            return;
        }
    }
    printf("File '%s' not found in directory '%s'.\n", name, root.name);
}

void freeFilesInDirectory(Directory *dir) {
    for (int i = 0; i < dir->fileCount; i++) {
        free(dir->files[i]);
    }
    dir->fileCount = 0;
}

void displayArtisticMenu() {
    printf("\n==============================\n");
    printf("     Simple File System       \n");
    printf("          ~~~~~~~~            \n");
    printf("==============================\n");
    printf(" 1. Create File              \n");
    printf(" 2. List Files               \n");
    printf(" 3. Read File                \n");
    printf(" 4. Exit                     \n");
    printf("==============================\n");
}

int main() {
    initDirectory(&root, "Root Directory");
    
    int choice;
    char filename[NAME_SIZE];
    char content[256];

    while (1) {
        displayArtisticMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the new line character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, NAME_SIZE, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                
                printf("Enter file content: ");
                fgets(content, 256, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                
                addFileToDirectory(&root, createFile(filename, content));
                break;

            case 2:
                listFiles(&root);
                break;

            case 3:
                printf("Enter filename to read: ");
                fgets(filename, NAME_SIZE, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                
                readFile(filename);
                break;

            case 4:
                freeFilesInDirectory(&root);
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}