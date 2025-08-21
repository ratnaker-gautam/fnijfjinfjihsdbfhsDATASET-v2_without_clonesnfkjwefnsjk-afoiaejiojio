//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FILES 10 // Maximum number of files allowed
#define MAX_FILE_SIZE 1024 // Maximum size of a file

// Data structure to represent a file
typedef struct file {
    char name[256]; // File name
    char data[MAX_FILE_SIZE]; // File data
    int size; // File size
} file;

// Data structure to represent the file system
typedef struct file_system {
    file files[MAX_FILES]; // Array of files
    int num_files; // Number of files in the file system
} file_system;

// Function to create a new file
void create_file(file_system *fs, char *name) {
    // Check if the file system is full
    if (fs->num_files >= MAX_FILES) {
        printf("File system is full!\n");
        return;
    }

    // Check if the file already exists
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("File already exists!\n");
            return;
        }
    }

    // Create a new file
    strcpy(fs->files[fs->num_files].name, name);
    fs->files[fs->num_files].size = 0;
    fs->num_files++;

    printf("File created successfully!\n");
}

// Function to delete a file
void delete_file(file_system *fs, char *name) {
    // Check if the file exists
    int index = -1;
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the file does not exist, return
    if (index == -1) {
        printf("File does not exist!\n");
        return;
    }

    // Delete the file
    for (int i = index; i < fs->num_files - 1; i++) {
        fs->files[i] = fs->files[i + 1];
    }
    fs->num_files--;

    printf("File deleted successfully!\n");
}

// Function to write data to a file
void write_file(file_system *fs, char *name, char *data) {
    // Check if the file exists
    int index = -1;
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the file does not exist, return
    if (index == -1) {
        printf("File does not exist!\n");
        return;
    }

    // Check if the file size is too large
    if (strlen(data) + fs->files[index].size > MAX_FILE_SIZE) {
        printf("File size is too large!\n");
        return;
    }

    // Write the data to the file
    strcat(fs->files[index].data, data);
    fs->files[index].size += strlen(data);

    printf("Data written to file successfully!\n");
}

// Function to read data from a file
void read_file(file_system *fs, char *name) {
    // Check if the file exists
    int index = -1;
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the file does not exist, return
    if (index == -1) {
        printf("File does not exist!\n");
        return;
    }

    // Read the data from the file
    printf("File data: %s\n", fs->files[index].data);
}

// Function to list all files in the file system
void list_files(file_system *fs) {
    printf("Files in the file system:\n");
    for (int i = 0; i < fs->num_files; i++) {
        printf("%s\n", fs->files[i].name);
    }
}

// Main function
int main() {
    // Create a new file system
    file_system fs;
    fs.num_files = 0;

    // Create some files
    create_file(&fs, "file1.txt");
    create_file(&fs, "file2.txt");
    create_file(&fs, "file3.txt");

    // Write some data to the files
    write_file(&fs, "file1.txt", "Hello, world!");
    write_file(&fs, "file2.txt", "This is a test file.");
    write_file(&fs, "file3.txt", "This is another test file.");

    // Read some data from the files
    read_file(&fs, "file1.txt");
    read_file(&fs, "file2.txt");
    read_file(&fs, "file3.txt");

    // List all the files in the file system
    list_files(&fs);

    // Delete a file
    delete_file(&fs, "file2.txt");

    // List all the files in the file system again
    list_files(&fs);

    return 0;
}