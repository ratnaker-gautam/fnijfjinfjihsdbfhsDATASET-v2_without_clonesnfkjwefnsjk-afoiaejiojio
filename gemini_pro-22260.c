//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define the maximum size of a file name
#define MAX_FILENAME_SIZE 256

// Define the maximum number of files in a directory
#define MAX_FILES_PER_DIRECTORY 10

// Define the maximum size of a file
#define MAX_FILE_SIZE 1024

// Define the file system structure
typedef struct {
    char name[MAX_FILENAME_SIZE];
    int size;
    char data[MAX_FILE_SIZE];
} File;

// Define the directory structure
typedef struct {
    char name[MAX_FILENAME_SIZE];
    File files[MAX_FILES_PER_DIRECTORY];
    int num_files;
} Directory;

// Define the file system root directory
Directory root_directory = {
    .name = "/",
    .num_files = 0,
};

// Create a new file
File *create_file(char *name, int size) {
    // Allocate memory for the file
    File *file = malloc(sizeof(File));

    // Set the file's name and size
    strcpy(file->name, name);
    file->size = size;

    // Return the file
    return file;
}

// Add a file to a directory
void add_file_to_directory(Directory *directory, File *file) {
    // Check if the directory is full
    if (directory->num_files >= MAX_FILES_PER_DIRECTORY) {
        fprintf(stderr, "Error: Directory is full\n");
        return;
    }

    // Add the file to the directory
    directory->files[directory->num_files++] = *file;
}

// Find a file in a directory
File *find_file_in_directory(Directory *directory, char *name) {
    // Iterate over the files in the directory
    for (int i = 0; i < directory->num_files; i++) {
        // Check if the file's name matches the given name
        if (strcmp(directory->files[i].name, name) == 0) {
            // Return the file
            return &directory->files[i];
        }
    }

    // Return NULL if the file was not found
    return NULL;
}

// Print the contents of a directory
void print_directory(Directory *directory) {
    // Iterate over the files in the directory
    for (int i = 0; i < directory->num_files; i++) {
        // Print the file's name and size
        printf("%s (%d bytes)\n", directory->files[i].name, directory->files[i].size);
    }
}

// Main function
int main() {
    // Create a new file
    File *file1 = create_file("file1.txt", 100);

    // Add the file to the root directory
    add_file_to_directory(&root_directory, file1);

    // Print the contents of the root directory
    print_directory(&root_directory);

    // Free the memory allocated for the file
    free(file1);

    return 0;
}