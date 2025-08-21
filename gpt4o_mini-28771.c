//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 50

typedef struct {
    char filename[FILENAME_LENGTH];
    char content[256];
    int isActive;
} File;

File fileSystem[MAX_FILES];

void initializeFileSystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        strcpy(fileSystem[i].filename, "");
        strcpy(fileSystem[i].content, "");
        fileSystem[i].isActive = 0;
    }
}

void createFile() {
    char name[FILENAME_LENGTH];
    printf("Enter the name of the file you want to create: ");
    scanf("%s", name);

    for (int i = 0; i < MAX_FILES; i++) {
        if (!fileSystem[i].isActive) {
            strcpy(fileSystem[i].filename, name);
            printf("What do you want to put in %s? (Don’t be boring!): ", name);
            scanf(" %[^\n]s", fileSystem[i].content);
            fileSystem[i].isActive = 1;
            printf("File %s created with the content: \"%s\". You're a genius!\n", name, fileSystem[i].content);
            return;
        }
    }
    printf("Oops! I’m full. I can’t take in more files. Blame my file diet!\n");
}

void readFile() {
    char name[FILENAME_LENGTH];
    printf("Enter the name of the file you want to read: ");
    scanf("%s", name);

    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive && strcmp(fileSystem[i].filename, name) == 0) {
            printf("Reading %s... Content is like:\n%s\n", name, fileSystem[i].content);
            return;
        }
    }
    printf("Sorry, I can't find %s. Did you accidentally delete it? \n", name);
}

void deleteFile() {
    char name[FILENAME_LENGTH];
    printf("Enter the name of the file you want to delete: ");
    scanf("%s", name);

    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive && strcmp(fileSystem[i].filename, name) == 0) {
            fileSystem[i].isActive = 0;
            printf("Bye-bye %s! I hope you were backed up somewhere... maybe in the Cloud?\n", name);
            return;
        }
    }
    printf("Uh-oh! I couldn't find %s to delete. Did it run away?\n", name);
}

void listFiles() {
    printf("Listing all files... Here’s the party list:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive) {
            printf("- %s\n", fileSystem[i].filename);
        }
    }
    printf("End of the party. No files left behind!\n");
}

int main() {
    initializeFileSystem();
    int option;

    while (1) {
        printf("\nWelcome to your Lazy File System! Choose an option:\n");
        printf("1. Create a new file\n");
        printf("2. Read a file\n");
        printf("3. Delete a file\n");
        printf("4. List all files\n");
        printf("5. Exit\n");
        printf("Option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                createFile();
                break;
            case 2:
                readFile();
                break;
            case 3:
                deleteFile();
                break;
            case 4:
                listFiles();
                break;
            case 5:
                printf("Goodbye! May your files always be in order...(or not, who cares!)\n");
                exit(0);
            default:
                printf("Oops! I don't understand. Choose a number between 1 and 5, not 7... because there’s no party at 7!\n");
        }
    }

    return 0;
}