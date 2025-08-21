//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 10000
#define MAX_LINE_LENGTH 100

// Structure to store file information
typedef struct {
    char *name;
    size_t size;
    size_t lines;
} file_info_t;

// Function to open a file and return its information
file_info_t *get_file_info(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Get the file size and number of lines
    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    size_t lines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        lines++;
    }

    // Create a structure to store the file information
    file_info_t *file_info = malloc(sizeof(file_info_t));
    file_info->name = strdup(filename);
    file_info->size = file_size;
    file_info->lines = lines;

    // Close the file
    fclose(file);

    return file_info;
}

// Function to print the file information
void print_file_info(file_info_t *file_info) {
    printf("File: %s\n", file_info->name);
    printf("Size: %zu bytes\n", file_info->size);
    printf("Lines: %zu\n", file_info->lines);
}

// Function to read a file line by line and print it
void read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        printf("%s\n", line);
    }

    fclose(file);
}

int main() {
    // Open a file and get its information
    file_info_t *file_info = get_file_info("example.txt");
    if (file_info == NULL) {
        return 1;
    }

    // Print the file information
    print_file_info(file_info);

    // Read the file line by line and print it
    read_file("example.txt");

    // Free the file information structure
    free(file_info);

    return 0;
}