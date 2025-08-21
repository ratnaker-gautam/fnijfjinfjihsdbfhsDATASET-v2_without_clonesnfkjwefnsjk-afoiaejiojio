//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a file line by line
void readFile(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    char line[1024];
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s\n", line);
    }
    fclose(file);
}

// Function to write a file line by line
void writeFile(const char *file_name) {
    FILE *file = fopen(file_name, "w");
    char line[1024];
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    printf("Writing to file %s...\n", file_name);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        fputs(line, file);
        printf("Wrote %s to file\n", line);
    }
    fclose(file);
}

int main() {
    // Read a file
    readFile("example.txt");

    // Write a file
    char line1[] = "Hello, world!";
    char line2[] = "This is a test.";
    writeFile("new_file.txt");

    // Read and write a file simultaneously
    FILE *file = fopen("example.txt", "r+");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    char line;
    while ((line = fgetc(file)) != EOF) {
        printf("%c", line);
    }
    fputs("This is a new line.", file);
    fclose(file);

    return 0;
}