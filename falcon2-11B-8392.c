//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH_LENGTH 100
#define MAX_FILE_NAME_LENGTH 20
#define MAX_FILES 10

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int permission;
} File;

typedef struct {
    char name[MAX_PATH_LENGTH];
    int count;
    File files[MAX_FILES];
} Directory;

Directory root;

void createFile(Directory* dir, char* name, int size, int permission) {
    if (dir->count >= MAX_FILES) {
        printf("Directory is full. Cannot create new file.\n");
        return;
    }
    dir->count++;
    strcpy(dir->files[dir->count - 1].name, name);
    dir->files[dir->count - 1].size = size;
    dir->files[dir->count - 1].permission = permission;
    printf("File '%s' created successfully.\n", name);
}

void listFiles(Directory* dir) {
    if (dir->count == 0) {
        printf("Directory is empty.\n");
        return;
    }
    printf("Directory: %s\n", dir->name);
    for (int i = 0; i < dir->count; i++) {
        printf(" - %s\n", dir->files[i].name);
    }
    printf("\n");
}

int main() {
    root.name[0] = '\0';
    root.count = 0;
    createFile(&root, "Romeo.txt", 100, 777);
    createFile(&root, "Juliet.txt", 200, 777);
    createFile(&root, "Romeo.doc", 300, 666);
    listFiles(&root);
    createFile(&root, "Romeo.jpg", 400, 555);
    listFiles(&root);
    createFile(&root, "Juliet.pdf", 500, 444);
    listFiles(&root);
    createFile(&root, "Romeo.mp3", 600, 333);
    listFiles(&root);
    createFile(&root, "Juliet.exe", 700, 222);
    listFiles(&root);
    createFile(&root, "Romeo.mdb", 800, 111);
    listFiles(&root);
    return 0;
}