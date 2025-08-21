//LLAMA2-13B DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

// Structure to represent a file
typedef struct {
    char *name;  // File name
    size_t size;  // File size
    unsigned int mode;  // File mode (readable, writable, executable)
    char *content;  // File content (only for text files)
} File;

// Structure to represent a directory
typedef struct {
    char *name;  // Directory name
    size_t num_files;  // Number of files in the directory
    File **files;  // Array of files in the directory
} Directory;

// Function to create a new file
File *create_file(char *name, size_t size, unsigned int mode) {
    File *file = (File *) malloc(sizeof(File));
    file->name = name;
    file->size = size;
    file->mode = mode;
    file->content = NULL;  // Initialize content for text files
    return file;
}

// Function to create a new directory
Directory *create_directory(char *name) {
    Directory *dir = (Directory *) malloc(sizeof(Directory));
    dir->name = name;
    dir->num_files = 0;
    dir->files = NULL;
    return dir;
}

// Function to list all files and directories in the current directory
void list_files(Directory *dir) {
    if (dir->num_files > 0) {
        printf("Files in %s:\n", dir->name);
        for (size_t i = 0; i < dir->num_files; i++) {
            File *file = dir->files[i];
            printf("%s (%zu bytes, %o)\n", file->name, file->size, file->mode);
        }
    } else {
        printf("No files in %s\n", dir->name);
    }
}

// Function to create a hard link to an existing file
File *create_hard_link(char *name, File *file) {
    File *link = create_file(name, file->size, file->mode);
    link->content = file->content;  // Copy content of the original file
    return link;
}

// Function to delete a file
void delete_file(File *file) {
    if (file->content != NULL) {
        free(file->content);  // Free the content of the file
    }
    free(file);  // Free the file structure
}

// Function to delete a directory and all its contents
void delete_directory(Directory *dir) {
    for (size_t i = 0; i < dir->num_files; i++) {
        File *file = dir->files[i];
        delete_file(file);
    }
    free(dir->files);  // Free the array of files
    free(dir);  // Free the directory structure
}

int main() {
    // Create the root directory
    Directory *root = create_directory("/");

    // Create some files and directories
    File *file1 = create_file("file1.txt", 100, 0666);
    File *file2 = create_file("file2.txt", 200, 0666);
    File *file3 = create_file("file3.txt", 300, 0666);
    Directory *dir1 = create_directory("dir1");
    Directory *dir2 = create_directory("dir2");

    // Add files and directories to the root directory
    root->files = (File **) realloc(root->files, (root->num_files + 3) * sizeof(File *));
    root->files[root->num_files] = file1;
    root->files[root->num_files + 1] = file2;
    root->files[root->num_files + 2] = file3;
    root->num_files += 3;

    // Create hard links to existing files
    File *link1 = create_hard_link("link1", file1);
    File *link2 = create_hard_link("link2", file2);

    // List all files and directories in the root directory
    list_files(root);

    // Delete a file
    delete_file(file3);

    // List all files and directories in the root directory again
    list_files(root);

    // Delete a directory and all its contents
    delete_directory(dir1);

    // List all files and directories in the root directory again
    list_files(root);

    return 0;
}