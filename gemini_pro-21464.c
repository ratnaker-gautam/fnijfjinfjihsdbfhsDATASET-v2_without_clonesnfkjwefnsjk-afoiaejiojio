//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our very own file system!
typedef struct {
    char name[256];
    int size;
    int blocks;
} File;

// Our virtual disk
#define DISK_SIZE 1024
char disk[DISK_SIZE];

// Current position on the disk
int disk_pos = 0;

// Our list of files
File files[100];

// Number of files
int num_files = 0;

// Function to create a new file
void create_file(char *name, int size) {
    // Check if there is enough space on the disk
    if (disk_pos + size > DISK_SIZE) {
        printf("Not enough space on the disk!\n");
        return;
    }

    // Create the file
    files[num_files].size = size;
    files[num_files].blocks = (size + 511) / 512;
    strcpy(files[num_files].name, name);

    // Write the file to the disk
    for (int i = 0; i < files[num_files].blocks; i++) {
        disk[disk_pos++] = 'a' + rand() % 26;
    }

    // Increment the number of files
    num_files++;
}

// Function to delete a file
void delete_file(char *name) {
    // Find the file
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // If the file was not found, return
    if (i == num_files) {
        printf("File not found!\n");
        return;
    }

    // Delete the file from the disk
    for (int j = 0; j < files[i].blocks; j++) {
        disk[disk_pos - files[i].blocks + j] = 0;
    }

    // Shift the files after the deleted file
    for (int j = i + 1; j < num_files; j++) {
        files[j - 1] = files[j];
    }

    // Decrement the number of files
    num_files--;
}

// Function to list all files
void list_files() {
    printf("Files:\n");
    for (int i = 0; i < num_files; i++) {
        printf("  %s (%d bytes)\n", files[i].name, files[i].size);
    }
}

// Main function
int main() {
    // Create some files
    create_file("hello.txt", 1024);
    create_file("world.txt", 2048);
    create_file("fun.txt", 4096);

    // List the files
    list_files();

    // Delete a file
    delete_file("world.txt");

    // List the files again
    list_files();

    return 0;
}