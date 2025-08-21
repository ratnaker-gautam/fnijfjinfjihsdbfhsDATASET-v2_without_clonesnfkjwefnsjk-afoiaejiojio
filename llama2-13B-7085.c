//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PATH 1024
#define MAX_LINE_LENGTH 1024

// Function to read a file line by line
void readFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        printf("%s\n", line);
    }
    fclose(file);
}

// Function to write a file line by line
void writeFile(const char* filename) {
    FILE* file = fopen(filename, "w");
    char line[MAX_LINE_LENGTH];
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    printf("Writing to file...\n");
    while (1) {
        printf("Enter a line: ");
        fgets(line, MAX_LINE_LENGTH, stdin);
        if (line[0] == '\0') {
            break;
        }
        fputs(line, file);
        printf("Wrote %s to file\n", line);
    }
    fclose(file);
}

int main() {
    // Example usage of readFile and writeFile
    char filename[] = "example.txt";
    readFile(filename);
    writeFile(filename);

    // Another example usage of readFile and writeFile
    char* filename2 = " another_example.txt";
    readFile(filename2);
    writeFile(filename2);

    return 0;
}