//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1000
#define MAX_LINE_LENGTH 100

// Function to read a file line by line and print it to the console
void readFile(const char* filePath) {
    FILE* file = fopen(filePath, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        printf("%s\n", line);
    }

    fclose(file);
}

// Function to write a string to a file
void writeStringToFile(const char* filePath, const char* str) {
    FILE* file = fopen(filePath, "w");
    if (!file) {
        perror("Error opening file");
        return;
    }

    fputs(str, file);
    fclose(file);
}

// Function to append a string to a file
void appendStringToFile(const char* filePath, const char* str) {
    FILE* file = fopen(filePath, "a");
    if (!file) {
        perror("Error opening file");
        return;
    }

    fputs(str, file);
    fclose(file);
}

int main() {
    // Example usage of readFile() function
    readFile("example.txt");

    // Example usage of writeStringToFile() function
    writeStringToFile("new_file.txt", "This is a new file");

    // Example usage of appendStringToFile() function
    appendStringToFile("existing_file.txt", "This is an existing file");

    return 0;
}