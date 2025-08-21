//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[100];
    int size;
    int allocated;
} File;

File* create_file(char* name, int size) {
    File* file = malloc(sizeof(File));
    if (file == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    strncpy(file->name, name, sizeof(file->name));
    file->size = size;
    file->allocated = size;
    return file;
}

int main() {
    File* root = create_file("Root", 4096);
    if (root == NULL) {
        return 1;
    }

    printf("Root file created with size %d\n", root->size);

    File* subdir = create_file("Subdir", 4096);
    if (subdir == NULL) {
        return 1;
    }

    printf("Subdir file created with size %d\n", subdir->size);

    File* file1 = create_file("File1", 1024);
    if (file1 == NULL) {
        return 1;
    }

    printf("File1 file created with size %d\n", file1->size);

    File* file2 = create_file("File2", 2048);
    if (file2 == NULL) {
        return 1;
    }

    printf("File2 file created with size %d\n", file2->size);

    File* file3 = create_file("File3", 512);
    if (file3 == NULL) {
        return 1;
    }

    printf("File3 file created with size %d\n", file3->size);

    // Print file system tree
    printf("File system tree:\n");
    printf(" - Root\n");
    printf("   - Subdir\n");
    printf("     - File1\n");
    printf("     - File2\n");
    printf("   - File3\n");

    printf("\n");

    return 0;
}