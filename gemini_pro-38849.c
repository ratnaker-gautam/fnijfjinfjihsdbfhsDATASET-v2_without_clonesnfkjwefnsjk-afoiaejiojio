//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system structure
typedef struct {
    char name[32];       // File name
    int size;            // File size in bytes
    char data[1024];     // File data
} File;

// File system
File files[10];
int num_files = 0;

// Create a new file
void create_file(char *name, int size) {
    if (num_files >= 10) {
        printf("Error: File system is full\n");
        return;
    }

    // Find an empty slot in the file system
    int i;
    for (i = 0; i < 10; i++) {
        if (files[i].name[0] == '\0') {
            break;
        }
    }

    if (i == 10) {
        printf("Error: File system is full\n");
        return;
    }

    // Create the new file
    strcpy(files[i].name, name);
    files[i].size = size;

    printf("File '%s' created\n", name);
}

// Delete a file
void delete_file(char *name) {
    // Find the file in the file system
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    if (i == 10) {
        printf("Error: File not found\n");
        return;
    }

    // Delete the file
    files[i].name[0] = '\0';
    files[i].size = 0;

    printf("File '%s' deleted\n", name);
}

// Print the file system
void print_file_system() {
    int i;
    for (i = 0; i < 10; i++) {
        if (files[i].name[0] != '\0') {
            printf("%s (%d bytes)\n", files[i].name, files[i].size);
        }
    }
}

// Main function
int main() {
    // Create a few files
    create_file("file1.txt", 100);
    create_file("file2.txt", 200);
    create_file("file3.txt", 300);

    // Print the file system
    print_file_system();

    // Delete a file
    delete_file("file2.txt");

    // Print the file system again
    print_file_system();

    return 0;
}