//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_FILES 100

// Structure to represent a file
typedef struct file {
    char name[100];
    int size;
    char data[1000];
} file;

// Array to store the files
file files[MAX_FILES];

// Number of files in the array
int num_files = 0;

// Function to add a file to the array
void add_file(char *name, int size, char *data) {
    // Check if the array is full
    if (num_files == MAX_FILES) {
        printf("Error: The array is full.\n");
        return;
    }

    // Copy the file data into the array
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].data, data);

    // Increment the number of files in the array
    num_files++;
}

// Function to print the files in the array
void print_files() {
    for (int i = 0; i < num_files; i++) {
        printf("File %d:\n", i + 1);
        printf("Name: %s\n", files[i].name);
        printf("Size: %d\n", files[i].size);
        printf("Data: %s\n\n", files[i].data);
    }
}

// Function to save the files in the array to a file
void save_files(char *filename) {
    FILE *fp;

    // Open the file for writing
    fp = fopen(filename, "w");

    // Write the number of files to the file
    fwrite(&num_files, sizeof(int), 1, fp);

    // Write the files to the file
    for (int i = 0; i < num_files; i++) {
        fwrite(&files[i].name, sizeof(char), 100, fp);
        fwrite(&files[i].size, sizeof(int), 1, fp);
        fwrite(&files[i].data, sizeof(char), 1000, fp);
    }

    // Close the file
    fclose(fp);
}

// Function to load the files from a file into the array
void load_files(char *filename) {
    FILE *fp;

    // Open the file for reading
    fp = fopen(filename, "r");

    // Read the number of files from the file
    fread(&num_files, sizeof(int), 1, fp);

    // Read the files from the file
    for (int i = 0; i < num_files; i++) {
        fread(&files[i].name, sizeof(char), 100, fp);
        fread(&files[i].size, sizeof(int), 1, fp);
        fread(&files[i].data, sizeof(char), 1000, fp);
    }

    // Close the file
    fclose(fp);
}

// Main function
int main() {
    // Add some files to the array
    add_file("file1.txt", 100, "This is the first file.");
    add_file("file2.txt", 200, "This is the second file.");
    add_file("file3.txt", 300, "This is the third file.");

    // Print the files in the array
    print_files();

    // Save the files in the array to a file
    save_files("files.dat");

    // Load the files from the file into the array
    load_files("files.dat");

    // Print the files in the array
    print_files();

    return 0;
}