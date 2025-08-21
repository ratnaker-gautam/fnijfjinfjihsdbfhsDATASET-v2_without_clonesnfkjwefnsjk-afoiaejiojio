//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024

// File structure
typedef struct file {
    char name[32];
    int size;
    char data[MAX_FILE_SIZE];
} File;

// Directory structure
typedef struct directory {
    char name[32];
    int num_files;
    File files[10];
} Directory;

// Create a new file
File* create_file(char* name, int size) {
    File* file = (File*)malloc(sizeof(File));
    strcpy(file->name, name);
    file->size = size;
    return file;
}

// Create a new directory
Directory* create_directory(char* name) {
    Directory* dir = (Directory*)malloc(sizeof(Directory));
    strcpy(dir->name, name);
    dir->num_files = 0;
    return dir;
}

// Add a file to a directory
void add_file_to_directory(Directory* dir, File* file) {
    dir->files[dir->num_files] = *file;
    dir->num_files++;
}

// List the contents of a directory
void list_directory(Directory* dir) {
    printf("Directory: %s\n", dir->name);
    for (int i = 0; i < dir->num_files; i++) {
        printf("  File: %s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

// Main function
int main() {
    // Create root directory
    Directory* root = create_directory("Root");

    // Create subdirectories
    Directory* cyberpunk = create_directory("Cyberpunk");
    Directory* music = create_directory("Music");

    // Create files
    File* cyberpunk_file = create_file("cyberpunk.txt", 100);
    File* music_file = create_file("music.mp3", 500);

    // Add files to directories
    add_file_to_directory(cyberpunk, cyberpunk_file);
    add_file_to_directory(music, music_file);

    // List root directory contents
    list_directory(root);

    // List cyberpunk subdirectory contents
    printf("\n cyberpunk directory:\n");
    list_directory(cyberpunk);

    // List music subdirectory contents
    printf("\n music directory:\n");
    list_directory(music);

    return 0;
}