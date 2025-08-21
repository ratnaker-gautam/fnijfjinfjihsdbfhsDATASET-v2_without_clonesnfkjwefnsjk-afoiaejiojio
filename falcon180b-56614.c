//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_SIZE 50

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    char content[100];
} File;

File fileSystem[MAX_FILES];
int numFiles;

void createFile(char* name, char* content) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }

    if (numFiles >= MAX_FILES) {
        printf("No more space for files.\n");
        return;
    }

    strcpy(fileSystem[numFiles].name, name);
    strcpy(fileSystem[numFiles].content, content);
    numFiles++;
}

void deleteFile(char* name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            memset(&fileSystem[i], 0, sizeof(File));
            numFiles--;
            return;
        }
    }
    printf("File not found.\n");
}

void readFile(char* name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            printf("Content of file %s:\n%s", name, fileSystem[i].content);
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    numFiles = 0;

    createFile("test.txt", "This is a test file.");
    createFile("example.txt", "Another example file.");

    readFile("test.txt");
    readFile("example.txt");

    deleteFile("test.txt");

    readFile("test.txt"); // Should print "File not found."
    readFile("example.txt");

    return 0;
}