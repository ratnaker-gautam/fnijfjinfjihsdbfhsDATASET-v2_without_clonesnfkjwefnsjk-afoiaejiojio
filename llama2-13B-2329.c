//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#define MAX_LENGTH 1024
#define MAX_FILE_NAME 256

// Function to read a file line by line and print it to the console
void read_file(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    char line[MAX_LENGTH];
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    while (fgets(line, MAX_LENGTH, file) != NULL) {
        printf("%s\n", line);
    }
    fclose(file);
}

// Function to write a string to a file
void write_string_to_file(const char *file_name, const char *string) {
    FILE *file = fopen(file_name, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    fputs(string, file);
    fclose(file);
}

// Function to delete a file
void delete_file(const char *file_name) {
    remove(file_name);
}

int main() {
    // Create a random file name
    char file_name[MAX_FILE_NAME];
    srand(time(NULL));
    snprintf(file_name, MAX_FILE_NAME, "genius_file_%d.txt", rand());

    // Create a file and write some data to it
    FILE *file = fopen(file_name, "w");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    char *data = "This is some sample data\n";
    fputs(data, file);
    fclose(file);

    // Read the file line by line and print it to the console
    read_file(file_name);

    // Delete the file
    delete_file(file_name);

    return 0;
}