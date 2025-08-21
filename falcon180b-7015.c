//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Define the maximum number of files that can be stored in the file system
#define MAX_FILES 100

//Define the structure of a file
typedef struct {
    char name[50];
    int size;
    int type;
} File;

//Define the structure of the file system
typedef struct {
    int num_files;
    File files[MAX_FILES];
} FileSystem;

//Initialize the file system
void init_filesystem(FileSystem* fs) {
    fs->num_files = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].name[0] = '\0';
        fs->files[i].size = 0;
        fs->files[i].type = 0;
    }
}

//Create a new file in the file system
void create_file(FileSystem* fs, char* name, int size, int type) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].name[0] == '\0') {
            strcpy(fs->files[i].name, name);
            fs->files[i].size = size;
            fs->files[i].type = type;
            fs->num_files++;
            return;
        }
    }
    printf("Error: File system is full.\n");
}

//Delete a file from the file system
void delete_file(FileSystem* fs, char* name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].name[0] = '\0';
            fs->num_files--;
            return;
        }
    }
    printf("Error: File not found.\n");
}

//Display the contents of the file system
void display_filesystem(FileSystem* fs) {
    printf("File System Contents:\n");
    printf("---------------------------------\n");
    printf("File Name\t\tSize\t\tType\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].name[0]!= '\0') {
            printf("%s\t\t%d\t\t%d\n", fs->files[i].name, fs->files[i].size, fs->files[i].type);
        }
    }
}

int main() {
    FileSystem fs;
    init_filesystem(&fs);

    create_file(&fs, "test.txt", 100, 1);
    create_file(&fs, "data.bin", 500, 2);

    display_filesystem(&fs);

    delete_file(&fs, "test.txt");

    display_filesystem(&fs);

    return 0;
}