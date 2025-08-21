//Falcon-180B DATASET v1.0 Category: File handling ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

// Structure to store the file information
typedef struct {
    char filename[MAX_LINE_LENGTH];
    int num_lines;
} FileInfo;

// Function to read the file and store the information in a structure
void read_file(FileInfo *file_info) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;

    // Open the file
    file = fopen(file_info->filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", file_info->filename);
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_lines++;
    }

    // Close the file
    fclose(file);

    // Store the information in the structure
    file_info->num_lines = num_lines;
}

// Function to write the file information to a text file
void write_file(FileInfo *file_info) {
    FILE *file;
    char filename[MAX_LINE_LENGTH];

    // Open the file for writing
    strcpy(filename, file_info->filename);
    strcat(filename, ".txt");
    file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error creating file: %s\n", filename);
        exit(1);
    }

    // Write the file information to the file
    fprintf(file, "Filename: %s\n", file_info->filename);
    fprintf(file, "Number of lines: %d\n", file_info->num_lines);

    // Close the file
    fclose(file);
}

int main() {
    char filename[MAX_LINE_LENGTH];
    FileInfo file_info;

    // Prompt the user for the filename
    printf("Enter the filename: ");
    fgets(filename, MAX_LINE_LENGTH, stdin);

    // Remove the newline character from the filename
    filename[strcspn(filename, "\n")] = '\0';

    // Copy the filename to the structure
    strcpy(file_info.filename, filename);

    // Read the file and store the information in the structure
    read_file(&file_info);

    // Write the file information to a text file
    write_file(&file_info);

    return 0;
}