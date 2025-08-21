//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: expert-level
// File system simulation example program in expert-level style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system structure
typedef struct {
    char name[32];
    int size;
    int type;
    int permissions;
} File;

// File system operations
void createFile(File* file, char* name, int size, int type, int permissions) {
    strcpy(file->name, name);
    file->size = size;
    file->type = type;
    file->permissions = permissions;
}

void deleteFile(File* file) {
    file->name[0] = '\0';
    file->size = 0;
    file->type = 0;
    file->permissions = 0;
}

void printFile(File* file) {
    printf("File: %s\n", file->name);
    printf("Size: %d\n", file->size);
    printf("Type: %d\n", file->type);
    printf("Permissions: %d\n", file->permissions);
}

// Main program
int main() {
    // Create file system
    File file1, file2, file3;
    createFile(&file1, "file1.txt", 1024, 1, 7);
    createFile(&file2, "file2.txt", 2048, 1, 7);
    createFile(&file3, "file3.txt", 4096, 1, 7);

    // Print file system
    printFile(&file1);
    printFile(&file2);
    printFile(&file3);

    // Delete file2
    deleteFile(&file2);

    // Print file system again
    printFile(&file1);
    printFile(&file2);
    printFile(&file3);

    return 0;
}