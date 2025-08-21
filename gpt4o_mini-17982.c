//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_FILES 10
#define MAX_NAME 50

typedef struct File {
    char name[MAX_NAME];
    int isOpen;
} File;

typedef struct Directory {
    char name[MAX_NAME];
    File files[MAX_FILES];
    int file_count;
} Directory;

void createFile(Directory *dir, const char *filename) {
    if (dir->file_count >= MAX_FILES) {
        printf("Error! %s is too full. Time to clean up and say goodbye to old files!\n", dir->name);
        return;
    }
    strcpy(dir->files[dir->file_count].name, filename);
    dir->files[dir->file_count].isOpen = 0;
    dir->file_count++;
    printf("Ahoy! Created a new file: %s in directory: %s\n", filename, dir->name);
}

void openFile(Directory *dir, const char *filename) {
    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, filename) == 0) {
            if (dir->files[i].isOpen) {
                printf("Whoa there! The file %s is already open! Close it before opening again.\n", filename);
            } else {
                dir->files[i].isOpen = 1;
                printf("Yippee! You've opened the file: %s\n", filename);
            }
            return;
        }
    }
    printf("Oops! The elusive file %s can’t be found in the magical directory %s!\n", filename, dir->name);
}

void closeFile(Directory *dir, const char *filename) {
    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, filename) == 0) {
            if (dir->files[i].isOpen) {
                dir->files[i].isOpen = 0;
                printf("File %s is now closed! Phew, that was a slippery one.\n", filename);
            } else {
                printf("File %s is already closed, just like my hopes and dreams!\n", filename);
            }
            return;
        }
    }
    printf("Cannot close what's not opened! File %s is hiding!\n", filename);
}

void listFiles(Directory *dir) {
    if (dir->file_count == 0) {
        printf("Directory %s is empty! Just like my fridge!\n", dir->name);
        return;
    }
    
    printf("Listing files in directory %s:\n", dir->name);
    for (int i = 0; i < dir->file_count; i++) {
        printf("File[%d]: %s - Status: %s\n", i + 1, dir->files[i].name, dir->files[i].isOpen ? "Open" : "Closed");
    }
}

int main() {
    Directory myDir;
    strcpy(myDir.name, "FunnyFiles");
    myDir.file_count = 0;

    createFile(&myDir, "Joke.txt");
    createFile(&myDir, "Prank.mp3");
    createFile(&myDir, "Meme.jpg");
    
    listFiles(&myDir);
    
    openFile(&myDir, "Joke.txt");
    openFile(&myDir, "Meme.jpg");
    openFile(&myDir, "InvisibleFile.txt");
    
    listFiles(&myDir);

    closeFile(&myDir, "Prank.mp3");
    closeFile(&myDir, "Joke.txt");
    
    listFiles(&myDir);
    
    createFile(&myDir, "YetAnotherSillyFile.txt");
    openFile(&myDir, "YetAnotherSillyFile.txt");
    
    listFiles(&myDir);
    
    closeFile(&myDir, "Meme.jpg");
    openFile(&myDir, "Meme.jpg"); // Reopen to show the humorous check

    printf("Thanks for playing with the Funny File System! Have a great day!\n");

    exit(0);
}