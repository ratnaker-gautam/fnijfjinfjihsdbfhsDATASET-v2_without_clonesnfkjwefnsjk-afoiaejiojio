//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCKSIZE 1024

// File system structure
typedef struct {
    char name[32];
    int size;
    int blocks[BLOCKSIZE];
} File;

// Directory structure
typedef struct {
    char name[32];
    int num_files;
    File files[10];
} Directory;

// Create a new file system
void create_fs() {
    // Create the root directory
    Directory root;
    strcpy(root.name, "/");
    root.num_files = 0;

    // Create a new file
    File file;
    strcpy(file.name, "test.txt");
    file.size = 1024;
    for (int i = 0; i < BLOCKSIZE; i++) {
        file.blocks[i] = -1;
    }

    // Add the file to the root directory
    root.files[root.num_files++] = file;

    // Write the file system to disk
    FILE *fp = fopen("fs.dat", "wb");
    fwrite(&root, sizeof(Directory), 1, fp);
    fclose(fp);
}

// Mount the file system
Directory *mount_fs() {
    // Open the file system file
    FILE *fp = fopen("fs.dat", "rb");
    if (fp == NULL) {
        return NULL;
    }

    // Read the root directory from disk
    Directory *root = malloc(sizeof(Directory));
    fread(root, sizeof(Directory), 1, fp);
    fclose(fp);

    return root;
}

// Unmount the file system
void unmount_fs(Directory *root) {
    // Write the root directory to disk
    FILE *fp = fopen("fs.dat", "wb");
    fwrite(root, sizeof(Directory), 1, fp);
    fclose(fp);

    // Free the root directory
    free(root);
}

// Create a new file
void create_file(Directory *root, char *name, int size) {
    // Find an empty slot in the root directory
    int i;
    for (i = 0; i < root->num_files; i++) {
        if (root->files[i].name == NULL) {
            break;
        }
    }

    // Create a new file
    File file;
    strcpy(file.name, name);
    file.size = size;
    for (int i = 0; i < BLOCKSIZE; i++) {
        file.blocks[i] = -1;
    }

    // Add the file to the root directory
    root->files[i] = file;
    root->num_files++;
}

// Delete a file
void delete_file(Directory *root, char *name) {
    // Find the file in the root directory
    int i;
    for (i = 0; i < root->num_files; i++) {
        if (strcmp(root->files[i].name, name) == 0) {
            break;
        }
    }

    // If the file was found, delete it
    if (i < root->num_files) {
        root->files[i] = root->files[root->num_files - 1];
        root->num_files--;
    }
}

// List the files in the root directory
void list_files(Directory *root) {
    for (int i = 0; i < root->num_files; i++) {
        printf("%s\n", root->files[i].name);
    }
}

// Main function
int main() {
    // Create a new file system
    create_fs();

    // Mount the file system
    Directory *root = mount_fs();

    // Create a new file
    create_file(root, "test.txt", 1024);

    // List the files in the root directory
    list_files(root);

    // Delete the file
    delete_file(root, "test.txt");

    // Unmount the file system
    unmount_fs(root);

    return 0;
}