//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple file system simulator
// This program simulates a file system with a single directory and multiple files.
// The directory can hold up to 10 files, and each file can hold up to 100 bytes of data.

// The directory structure
struct directory {
    char files[10][100];
    int file_count;
};

// The file structure
struct file {
    char data[100];
    int size;
};

// The file system
struct file_system {
    struct directory directory;
    struct file files[10];
    int file_count;
};

// Initialize the file system
void init_file_system(struct file_system *fs) {
    fs->directory.file_count = 0;
    fs->file_count = 0;
}

// Create a new file
int create_file(struct file_system *fs, char *name) {
    if (fs->file_count >= 10) {
        return -1; // Error: Too many files
    }

    strcpy(fs->files[fs->file_count].data, name);
    fs->files[fs->file_count].size = 0;
    fs->file_count++;

    return 0;
}

// Open a file
struct file *open_file(struct file_system *fs, char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].data, name) == 0) {
            return &fs->files[i];
        }
    }

    return NULL; // Error: File not found
}

// Write data to a file
int write_file(struct file *file, char *data, int size) {
    if (file->size + size > 100) {
        return -1; // Error: File is full
    }

    memcpy(file->data + file->size, data, size);
    file->size += size;

    return 0;
}

// Read data from a file
int read_file(struct file *file, char *data, int size) {
    if (size > file->size) {
        return -1; // Error: Not enough data in file
    }

    memcpy(data, file->data, size);

    return 0;
}

// Close a file
void close_file(struct file *file) {
    // Do nothing
}

// Delete a file
int delete_file(struct file_system *fs, char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].data, name) == 0) {
            // Move the last file to the current position
            fs->files[i] = fs->files[fs->file_count - 1];
            fs->file_count--;

            return 0;
        }
    }

    return -1; // Error: File not found
}

// List the files in the directory
void list_files(struct file_system *fs) {
    for (int i = 0; i < fs->directory.file_count; i++) {
        printf("%s\n", fs->directory.files[i]);
    }
}

// Main function
int main() {
    // Create a new file system
    struct file_system fs;
    init_file_system(&fs);

    // Create a new file
    create_file(&fs, "file1.txt");

    // Open the file
    struct file *file = open_file(&fs, "file1.txt");

    // Write data to the file
    write_file(file, "Hello, world!", 12);

    // Read data from the file
    char data[100];
    read_file(file, data, 12);

    // Close the file
    close_file(file);

    // Delete the file
    delete_file(&fs, "file1.txt");

    // List the files in the directory
    list_files(&fs);

    return 0;
}