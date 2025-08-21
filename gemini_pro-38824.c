//GEMINI-pro DATASET v1.0 Category: File handling ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a new file
void createFile(char *fileName) {
    // Open the file in write mode
    FILE *fp = fopen(fileName, "w");

    // Check if the file was opened successfully
    if (fp == NULL) {
        printf("Error opening file %s\n", fileName);
        exit(1);
    }

    // Write some data to the file
    fprintf(fp, "This is a new file created by the createFile() function.\n");

    // Close the file
    fclose(fp);
}

// Function to read a file
void readFile(char *fileName) {
    // Open the file in read mode
    FILE *fp = fopen(fileName, "r");

    // Check if the file was opened successfully
    if (fp == NULL) {
        printf("Error opening file %s\n", fileName);
        exit(1);
    }

    // Read the data from the file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }

    // Close the file
    fclose(fp);
}

// Function to append data to a file
void appendToFile(char *fileName, char *data) {
    // Open the file in append mode
    FILE *fp = fopen(fileName, "a");

    // Check if the file was opened successfully
    if (fp == NULL) {
        printf("Error opening file %s\n", fileName);
        exit(1);
    }

    // Append the data to the file
    fprintf(fp, "%s", data);

    // Close the file
    fclose(fp);
}

// Function to delete a file
void deleteFile(char *fileName) {
    // Remove the file
    if (remove(fileName) != 0) {
        printf("Error deleting file %s\n", fileName);
        exit(1);
    }
}

// Main function
int main() {
    // Create a new file
    createFile("newfile.txt");

    // Read the file
    readFile("newfile.txt");

    // Append data to the file
    appendToFile("newfile.txt", "This is some new data that was appended to the file.\n");

    // Read the file again
    readFile("newfile.txt");

    // Delete the file
    deleteFile("newfile.txt");

    return 0;
}