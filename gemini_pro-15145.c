//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILE_SIZE 1024

// File system structure
typedef struct fs {
    char files[MAX_FILES][MAX_FILE_SIZE];
    int file_sizes[MAX_FILES];
} fs_t;

// Initialize the file system
fs_t fs;

// Create a new file
int create_file(char *filename) {
    int i;

    // Find an empty file slot
    for (i = 0; i < MAX_FILES; i++) {
        if (fs.files[i][0] == '\0') {
            break;
        }
    }

    // If no empty file slot found, return error
    if (i == MAX_FILES) {
        return -1;
    }

    // Copy filename to file system
    strcpy(fs.files[i], filename);
    fs.file_sizes[i] = 0;

    return 0;
}

// Write data to a file
int write_file(char *filename, char *data, int size) {
    int i;

    // Find the file
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(fs.files[i], filename) == 0) {
            break;
        }
    }

    // If file not found, return error
    if (i == MAX_FILES) {
        return -1;
    }

    // Check if there is enough space in the file
    if (fs.file_sizes[i] + size > MAX_FILE_SIZE) {
        return -1;
    }

    // Copy data to file system
    memcpy(fs.files[i] + fs.file_sizes[i], data, size);
    fs.file_sizes[i] += size;

    return 0;
}

// Read data from a file
int read_file(char *filename, char *data, int size) {
    int i;

    // Find the file
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(fs.files[i], filename) == 0) {
            break;
        }
    }

    // If file not found, return error
    if (i == MAX_FILES) {
        return -1;
    }

    // Check if there is enough data in the file
    if (fs.file_sizes[i] < size) {
        return -1;
    }

    // Copy data from file system
    memcpy(data, fs.files[i], size);

    return 0;
}

// Delete a file
int delete_file(char *filename) {
    int i;

    // Find the file
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(fs.files[i], filename) == 0) {
            break;
        }
    }

    // If file not found, return error
    if (i == MAX_FILES) {
        return -1;
    }

    // Clear file data
    memset(fs.files[i], 0, MAX_FILE_SIZE);
    fs.file_sizes[i] = 0;

    return 0;
}

// List all files
void list_files() {
    int i;

    // Print file names
    for (i = 0; i < MAX_FILES; i++) {
        if (fs.files[i][0] != '\0') {
            printf("%s\n", fs.files[i]);
        }
    }
}

// Main function
int main() {
    // Initialize file system
    memset(&fs, 0, sizeof(fs));

    // Create some files
    create_file("file1.txt");
    create_file("file2.txt");
    create_file("file3.txt");

    // Write data to files
    write_file("file1.txt", "Hello, world!", 13);
    write_file("file2.txt", "This is a test.", 14);
    write_file("file3.txt", "This is another test.", 19);

    // Read data from files
    char data[MAX_FILE_SIZE];
    read_file("file1.txt", data, MAX_FILE_SIZE);
    printf("%s\n", data);
    read_file("file2.txt", data, MAX_FILE_SIZE);
    printf("%s\n", data);
    read_file("file3.txt", data, MAX_FILE_SIZE);
    printf("%s\n", data);

    // Delete some files
    delete_file("file2.txt");
    delete_file("file3.txt");

    // List all files
    list_files();

    return 0;
}