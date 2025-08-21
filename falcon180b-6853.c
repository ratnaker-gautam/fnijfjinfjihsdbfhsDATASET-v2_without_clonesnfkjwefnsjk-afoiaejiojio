//Falcon-180B DATASET v1.0 Category: File handling ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a new directory
void mkdir(char* path) {
    char* newPath = malloc(strlen(path) + 2);
    strcpy(newPath, path);
    strcat(newPath, "/");
    mkdir(newPath);
    free(newPath);
}

// Function to create a new file
void createFile(char* path) {
    FILE* file = fopen(path, "w");
    if (file == NULL) {
        perror("Error creating file");
        exit(1);
    }
    fclose(file);
}

// Function to write to a file
void writeToFile(char* path, char* content) {
    FILE* file = fopen(path, "a");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }
    fprintf(file, "%s", content);
    fclose(file);
}

// Function to read from a file
void readFromFile(char* path) {
    FILE* file = fopen(path, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }
    char ch;
    while ((ch = fgetc(file))!= EOF) {
        printf("%c", ch);
    }
    fclose(file);
}

int main() {
    // Example usage
    char* dirPath = "exampleDirectory";
    char* filePath = "exampleFile.txt";

    // Create a new directory
    mkdir(dirPath);

    // Create a new file
    createFile(filePath);

    // Write to the file
    char* content = "Hello, world!";
    writeToFile(filePath, content);

    // Read from the file
    readFromFile(filePath);

    return 0;
}