//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system data structures
typedef struct {
    char name[32];
    int size;
    int blocks;
} File;

typedef struct {
    int num_files;
    File files[10];
} Directory;

// In-memory file system
Directory fs;

// File operations
void create_file(char *name, int size) {
    // Check if file already exists
    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            printf("File already exists\n");
            return;
        }
    }

    // Create new file
    strcpy(fs.files[fs.num_files].name, name);
    fs.files[fs.num_files].size = size;
    fs.files[fs.num_files].blocks = (size + 1023) / 1024;
    fs.num_files++;
}

void delete_file(char *name) {
    // Find file index
    int index = -1;
    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Delete file
    if (index >= 0) {
        for (int i = index; i < fs.num_files - 1; i++) {
            fs.files[i] = fs.files[i + 1];
        }
        fs.num_files--;
    } else {
        printf("File not found\n");
    }
}

void list_files() {
    printf("Files:\n");
    for (int i = 0; i < fs.num_files; i++) {
        printf("%s (%d bytes, %d blocks)\n", fs.files[i].name, fs.files[i].size, fs.files[i].blocks);
    }
}

int main() {
    // Initialize file system
    fs.num_files = 0;

    // Create some files
    create_file("myfile.txt", 1024);
    create_file("myimage.jpg", 2048);
    create_file("myvideo.mp4", 4096);

    // List files
    list_files();

    // Delete a file
    delete_file("myimage.jpg");

    // List files again
    list_files();

    return 0;
}