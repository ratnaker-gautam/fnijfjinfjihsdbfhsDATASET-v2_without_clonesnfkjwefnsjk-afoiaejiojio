//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a file name
#define MAX_FILENAME_SIZE 256

// Define the maximum number of files that can be stored in the file system
#define MAX_FILES 100

// Define the maximum size of a file
#define MAX_FILE_SIZE 1024

// Define the file system structure
typedef struct {
    char *name;
    int size;
    char *data;
} file;

// Define the file system
file files[MAX_FILES];

// Initialize the file system
void init_filesystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].name = NULL;
        files[i].size = 0;
        files[i].data = NULL;
    }
}

// Create a new file
file *create_file(char *name, int size) {
    // Check if there is enough space for the new file
    if (size > MAX_FILE_SIZE) {
        printf("Error: File size too large.\n");
        return NULL;
    }

    // Find an empty slot in the file system
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].name == NULL) {
            // Allocate memory for the new file
            files[i].name = malloc(MAX_FILENAME_SIZE);
            files[i].data = malloc(size);

            // Copy the file name and size
            strcpy(files[i].name, name);
            files[i].size = size;

            // Return the new file
            return &files[i];
        }
    }

    // No empty slots available
    printf("Error: File system full.\n");
    return NULL;
}

// Open an existing file
file *open_file(char *name) {
    // Find the file in the file system
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            // Return the file
            return &files[i];
        }
    }

    // File not found
    printf("Error: File not found.\n");
    return NULL;
}

// Read data from a file
int read_file(file *file, char *buffer, int size) {
    // Check if the file is open
    if (file == NULL) {
        printf("Error: File not open.\n");
        return -1;
    }

    // Check if the buffer is large enough
    if (size > file->size) {
        printf("Error: Buffer too small.\n");
        return -1;
    }

    // Copy the data from the file to the buffer
    memcpy(buffer, file->data, size);

    // Return the number of bytes read
    return size;
}

// Write data to a file
int write_file(file *file, char *buffer, int size) {
    // Check if the file is open
    if (file == NULL) {
        printf("Error: File not open.\n");
        return -1;
    }

    // Check if the file is large enough
    if (size > file->size) {
        printf("Error: File too small.\n");
        return -1;
    }

    // Copy the data from the buffer to the file
    memcpy(file->data, buffer, size);

    // Return the number of bytes written
    return size;
}

// Close a file
void close_file(file *file) {
    // Check if the file is open
    if (file == NULL) {
        printf("Error: File not open.\n");
        return;
    }

    // Free the memory used by the file
    free(file->name);
    free(file->data);

    // Mark the file as closed
    file->name = NULL;
    file->size = 0;
    file->data = NULL;
}

// Delete a file
void delete_file(char *name) {
    // Find the file in the file system
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            // Close the file
            close_file(&files[i]);

            // Free the memory used by the file
            free(files[i].name);
            free(files[i].data);

            // Mark the file as deleted
            files[i].name = NULL;
            files[i].size = 0;
            files[i].data = NULL;

            return;
        }
    }

    // File not found
    printf("Error: File not found.\n");
}

// List the files in the file system
void list_files() {
    // Print the list of files
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].name != NULL) {
            printf("%s\n", files[i].name);
        }
    }
}

// Main function
int main() {
    // Initialize the file system
    init_filesystem();

    // Create a new file
    file *file = create_file("test.txt", 1024);

    // Write data to the file
    write_file(file, "Hello world!", 12);

    // Read data from the file
    char buffer[1024];
    read_file(file, buffer, 1024);

    // Print the data
    printf("%s\n", buffer);

    // Close the file
    close_file(file);

    // Delete the file
    delete_file("test.txt");

    // List the files in the file system
    list_files();

    return 0;
}