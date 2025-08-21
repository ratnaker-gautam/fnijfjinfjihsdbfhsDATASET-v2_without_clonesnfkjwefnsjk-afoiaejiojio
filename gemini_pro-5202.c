//GEMINI-pro DATASET v1.0 Category: File handling ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a line in the file
#define MAX_LINE_SIZE 1024

// Function to read a file line by line and print it to the console
void readFile(char *filename) {
    // Open the file in read mode
    FILE *file = fopen(filename, "r");

    // Check if the file was opened successfully
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Read the file line by line and print it to the console
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)) {
        printf("%s", line);
    }

    // Close the file
    fclose(file);
}

// Function to write a string to a file
void writeFile(char *filename, char *str) {
    // Open the file in write mode
    FILE *file = fopen(filename, "w");

    // Check if the file was opened successfully
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Write the string to the file
    fprintf(file, "%s", str);

    // Close the file
    fclose(file);
}

// Function to append a string to a file
void appendFile(char *filename, char *str) {
    // Open the file in append mode
    FILE *file = fopen(filename, "a");

    // Check if the file was opened successfully
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Write the string to the file
    fprintf(file, "%s", str);

    // Close the file
    fclose(file);
}

int main() {
    // Read a file line by line and print it to the console
    readFile("input.txt");

    // Write a string to a file
    writeFile("output.txt", "Hello world!");

    // Append a string to a file
    appendFile("output.txt", "\nThis is a new line.");

    return 0;
}