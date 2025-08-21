//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_FILE_SIZE 10000

// Structure to represent a file
typedef struct {
    char name[MAX_NAME_LENGTH];
    char content[MAX_FILE_SIZE];
} File;

// Structure to represent a directory
typedef struct {
    char name[MAX_NAME_LENGTH];
    File files[10];
    int num_files;
} Directory;

// Function to create a new file
File* create_file(char* name, char* content) {
    File* file = (File*)malloc(sizeof(File));
    strcpy(file->name, name);
    strcpy(file->content, content);
    return file;
}

// Function to create a new directory
Directory* create_directory(char* name) {
    Directory* directory = (Directory*)malloc(sizeof(Directory));
    strcpy(directory->name, name);
    directory->num_files = 0;
    return directory;
}

// Function to add a file to a directory
void add_file_to_directory(Directory* directory, File* file) {
    directory->files[directory->num_files] = *file;
    directory->num_files++;
}

// Function to delete a file from a directory
void delete_file_from_directory(Directory* directory, char* name) {
    int i;
    for (i = 0; i < directory->num_files; i++) {
        if (strcmp(directory->files[i].name, name) == 0) {
            break;
        }
    }
    if (i < directory->num_files) {
        memmove(&directory->files[i], &directory->files[i+1], (directory->num_files - i - 1) * sizeof(File));
        directory->num_files--;
    }
}

// Function to list all files in a directory
void list_files(Directory* directory) {
    int i;
    for (i = 0; i < directory->num_files; i++) {
        printf("%s\n", directory->files[i].name);
    }
}

int main() {
    // Create a directory
    Directory* root = create_directory("root");

    // Create some files
    File* file1 = create_file("file1.txt", "This is the content of file1.");
    File* file2 = create_file("file2.txt", "This is the content of file2.");

    // Add files to the directory
    add_file_to_directory(root, file1);
    add_file_to_directory(root, file2);

    // List all files in the directory
    list_files(root);

    // Delete a file
    delete_file_from_directory(root, "file1.txt");

    // List all files in the directory again
    list_files(root);

    // Clean up
    free(root);
    free(file1);
    free(file2);

    return 0;
}