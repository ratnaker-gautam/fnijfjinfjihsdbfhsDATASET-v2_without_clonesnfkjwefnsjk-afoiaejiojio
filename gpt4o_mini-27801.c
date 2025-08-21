//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_SIZE 50

typedef struct {
    char name[FILE_NAME_SIZE];
    int isActive;
} File;

File fileSystem[MAX_FILES];

void initializeFileSystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        fileSystem[i].isActive = 0;
        strcpy(fileSystem[i].name, "");
    }
}

void createAFile() {
    char fileName[FILE_NAME_SIZE];
    printf("🌟 Enter the name of the magical file to create: ");
    scanf("%s", fileName);

    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive == 0) {
            strcpy(fileSystem[i].name, fileName);
            fileSystem[i].isActive = 1;
            printf("🪄 File '%s' created!\n", fileName);
            return;
        }
    }
    printf("😱 Oops! No space left for more files!\n");
}

void deleteAFile() {
    char fileName[FILE_NAME_SIZE];
    printf("🗑️ Name of the file to vanish: ");
    scanf("%s", fileName);

    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive == 1 && strcmp(fileSystem[i].name, fileName) == 0) {
            fileSystem[i].isActive = 0;
            printf("🚀 File '%s' vanished into thin air!\n", fileName);
            return;
        }
    }
    printf("🤷‍♂️ File '%s' not found!\n", fileName);
}

void listAllTheFiles() {
    printf("🗂️ Here are the enchanted files:\n");
    int found = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isActive) {
            printf("- %s\n", fileSystem[i].name);
            found = 1;
        }
    }
    if (!found) {
        printf("🌌 No magical files exist in this realm!\n");
    }
}

void magicalLoop() {
    int choice;
    do {
        printf("\n🤔 Welcome to the File System Simulator!\n");
        printf("1. Create a File\n");
        printf("2. Delete a File\n");
        printf("3. List All Files\n");
        printf("4. Exit the Realm\n");
        printf("🎩 Choose your destiny (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAFile();
                break;
            case 2:
                deleteAFile();
                break;
            case 3:
                listAllTheFiles();
                break;
            case 4:
                printf("🌈 Farewell, brave traveller!\n");
                break;
            default:
                printf("🔄 Invalid choice, try again!\n");
                break;
        }
    } while (choice != 4);
}

int main() {
    printf("🌀 Initializing the Mystical File System...\n");
    initializeFileSystem();
    magicalLoop();
    return 0;
}