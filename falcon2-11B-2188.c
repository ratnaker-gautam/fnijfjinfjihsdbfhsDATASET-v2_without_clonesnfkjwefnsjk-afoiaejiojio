//Falcon2-11B DATASET v1.0 Category: File handling ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a new file if it doesn't already exist
void createFile(const char* filename) {
    FILE* file = fopen(filename, "w+");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not create file '%s'\n", filename);
        exit(1);
    }
    fclose(file);
}

// Function to read from a file and print its contents to stdout
void readFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        printf("%s", buffer);
    }

    fclose(file);
}

// Function to write to a file and print its contents to stdout
void writeFile(const char* filename, const char* text) {
    FILE* file = fopen(filename, "w+");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not create file '%s'\n", filename);
        exit(1);
    }

    fprintf(file, "%s", text);
    fclose(file);
}

// Main program
int main() {
    // Create a new file if it doesn't exist
    createFile("example.txt");

    // Read from a file and print its contents to stdout
    readFile("example.txt");

    // Write to a file and print its contents to stdout
    writeFile("example.txt", "Hello, world!");

    return 0;
}