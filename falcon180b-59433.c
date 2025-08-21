//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_SIZE 1024
#define MAX_FILE_COUNT 100

typedef struct {
    char name[32];
    int size;
    int inode;
} File;

typedef struct {
    int count;
    int inode;
    File files[MAX_FILE_COUNT];
} Directory;

int create_file(Directory *dir, char *name, int size) {
    int i;
    for (i = 0; i < dir->count; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("File already exists.\n");
            return -1;
        }
    }
    if (dir->count >= MAX_FILE_COUNT) {
        printf("Directory is full.\n");
        return -1;
    }
    dir->files[dir->count].name[0] = '\0';
    strcpy(dir->files[dir->count].name, name);
    dir->files[dir->count].size = size;
    dir->files[dir->count].inode = dir->inode;
    dir->count++;
    return dir->files[dir->count - 1].inode;
}

int delete_file(Directory *dir, char *name) {
    int i;
    for (i = 0; i < dir->count; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            dir->files[i].name[0] = '\0';
            dir->count--;
            return 0;
        }
    }
    printf("File not found.\n");
    return -1;
}

int main() {
    Directory root;
    root.count = 0;
    root.inode = 1;
    create_file(&root, "file1.txt", 100);
    create_file(&root, "file2.txt", 200);
    delete_file(&root, "file1.txt");
    return 0;
}