//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 10
#define MAX_NAME_LENGTH 25

typedef struct {
    char name[MAX_NAME_LENGTH];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} Directory;

void createFile(Directory *dir, const char *fileName, int size) {
    if(dir->fileCount >= MAX_FILES) {
        printf("Oops! Directory full! Can't fit more files, trying to hold a buffet! \n");
        return;
    }
    strncpy(dir->files[dir->fileCount].name, fileName, MAX_NAME_LENGTH);
    dir->files[dir->fileCount].size = size;
    dir->fileCount++;
    printf("Created file: %s (%d bytes)! It is ready for some action! \n", fileName, size);
}

void displayFiles(const Directory *dir) {
    if(dir->fileCount == 0) {
        printf("No files in this directory! Just empty spaces waiting to be filled! \n");
        return;
    }
    printf("Listing files in the directory:\n");
    for(int i = 0; i < dir->fileCount; i++) {
        printf("File %d: %s (%d bytes) - A masterpiece of digital art! \n", i + 1, dir->files[i].name, dir->files[i].size);
    }
}

void deleteFile(Directory *dir, const char *fileName) {
    for(int i = 0; i < dir->fileCount; i++) {
        if(strcmp(dir->files[i].name, fileName) == 0) {
            printf("File %s deleted! It won't be missed, let’s throw a goodbye party! 🎉 \n", fileName);
            for(int j = i; j < dir->fileCount - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->fileCount--;
            return;
        }
    }
    printf("File %s not found! It must have taken a long vacation. 🏖️ \n", fileName);
}

void findFile(const Directory *dir, const char *fileName) {
    for(int i = 0; i < dir->fileCount; i++) {
        if(strcmp(dir->files[i].name, fileName) == 0) {
            printf("File %s found! It's still here, generously sharing its %d bytes! 🍰 \n", fileName, dir->files[i].size);
            return;
        }
    }
    printf("File %s not found! It's like looking for a sock in a washing machine! 🧦 \n", fileName);
}

void randomFileOperations(Directory *dir) {
    char *fileNames[] = {"fileA.txt", "fileB.txt", "fileC.txt", "fileD.txt", "fileE.txt"};
    srand(time(NULL));
    for(int i = 0; i < 5; i++) {
        int size = rand() % 1000;
        createFile(dir, fileNames[i], size);
    }

    displayFiles(dir);

    // Randomly find or delete files
    for(int i = 0; i < 5; i++) {
        if (rand() % 2) {
            findFile(dir, fileNames[i]);
        } else {
            deleteFile(dir, fileNames[i]);
        }
    }

    displayFiles(dir);
}

int main() {
    Directory myDirectory = { .fileCount = 0 };
    printf("Welcome to the Directory Simulation! The world where files roam free! 🥳 \n\n");

    randomFileOperations(&myDirectory);

    printf("\nFinal list of files in the directory! Drumroll, please! 🥁\n");
    displayFiles(&myDirectory);

    printf("\nThank you for using our file adventure land! Come back for more fun! 👋 \n");
    return 0;
}