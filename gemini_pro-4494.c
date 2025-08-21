//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// File system structure
typedef struct {
    char name[32];
    int size;
    time_t modified;
} File;

// Directory structure
typedef struct {
    char name[32];
    int num_files;
    File files[10];
} Directory;

// Initialize the file system
Directory root_dir = {
    .name = "root",
    .num_files = 0,
};

// Create a new file
void create_file(char *name, int size) {
    // Check if the file already exists
    for (int i = 0; i < root_dir.num_files; i++) {
        if (strcmp(root_dir.files[i].name, name) == 0) {
            printf("Error: File already exists\n");
            return;
        }
    }

    // Create the new file
    File new_file = {
        .name = name,
        .size = size,
        .modified = time(NULL),
    };

    // Add the new file to the directory
    root_dir.files[root_dir.num_files++] = new_file;
}

// Delete a file
void delete_file(char *name) {
    // Find the file to delete
    int index = -1;
    for (int i = 0; i < root_dir.num_files; i++) {
        if (strcmp(root_dir.files[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the file was not found, return an error
    if (index == -1) {
        printf("Error: File not found\n");
        return;
    }

    // Remove the file from the directory
    for (int i = index; i < root_dir.num_files - 1; i++) {
        root_dir.files[i] = root_dir.files[i + 1];
    }

    // Decrement the number of files in the directory
    root_dir.num_files--;
}

// Print the file system
void print_file_system() {
    printf("File system:\n");
    printf("  Directory: %s\n", root_dir.name);
    for (int i = 0; i < root_dir.num_files; i++) {
        printf("    File: %s, Size: %d, Modified: %s\n", root_dir.files[i].name, root_dir.files[i].size, ctime(&root_dir.files[i].modified));
    }
}

// Main function
int main() {
    // Create some files
    create_file("file1.txt", 100);
    create_file("file2.txt", 200);
    create_file("file3.txt", 300);

    // Print the file system
    print_file_system();

    // Delete a file
    delete_file("file2.txt");

    // Print the file system
    print_file_system();

    return 0;
}