//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 200

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int isActive;
} File;

File fileSystem[MAX_FILES];

void initializeFileSystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        fileSystem[i].isActive = 0;
    }
}

void createFile() {
    char fileName[FILENAME_LENGTH];
    for (int i = 0; i < MAX_FILES; i++) {
        if (!fileSystem[i].isActive) {
            printf("Enter filename to create: ");
            scanf("%s", fileName);
            strncpy(fileSystem[i].name, fileName, FILENAME_LENGTH);
            fileSystem[i].isActive = 1;
            printf("File '%s' created successfully.\n", fileName);
            return;
        }
    }
    printf("File system is full. Cannot create more files.\n");
}

void writeFile() {
    char fileName[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    printf("Enter filename to write to: ");
    scanf("%s", fileName);

    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive && strcmp(fileSystem[i].name, fileName) == 0) {
            printf("Enter content to write: ");
            getchar(); // Clear newline buffer
            fgets(content, FILE_CONTENT_LENGTH, stdin);
            strncpy(fileSystem[i].content, content, FILE_CONTENT_LENGTH);
            printf("Content written to '%s'.\n", fileName);
            return;
        }
    }
    printf("File '%s' not found.\n", fileName);
}

void readFile() {
    char fileName[FILENAME_LENGTH];
    printf("Enter filename to read: ");
    scanf("%s", fileName);

    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive && strcmp(fileSystem[i].name, fileName) == 0) {
            printf("Content of '%s':\n%s", fileName, fileSystem[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", fileName);
}

void deleteFile() {
    char fileName[FILENAME_LENGTH];
    printf("Enter filename to delete: ");
    scanf("%s", fileName);

    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive && strcmp(fileSystem[i].name, fileName) == 0) {
            fileSystem[i].isActive = 0;
            printf("File '%s' deleted successfully.\n", fileName);
            return;
        }
    }
    printf("File '%s' not found.\n", fileName);
}

void listFiles() {
    printf("Files in the system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive) {
            printf("- %s\n", fileSystem[i].name);
        }
    }
}

int main() {
    int choice;
    initializeFileSystem();

    while (1) {
        printf("\nFile System Simulation\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createFile();
                break;
            case 2:
                writeFile();
                break;
            case 3:
                readFile();
                break;
            case 4:
                deleteFile();
                break;
            case 5:
                listFiles();
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}