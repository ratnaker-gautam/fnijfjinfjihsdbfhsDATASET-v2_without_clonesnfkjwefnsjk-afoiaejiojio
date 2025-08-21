//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>

// Define constants and variables
#define MAX_PATH 1024
#define MAX_FILE_NAME 64
#define FILE_EXT ".txt"

// Function to read a file line by line
void read_file(char *file_name) {
    FILE *file = fopen(file_name, "r");
    char line[1024];
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    while (fgets(line, 1024, file) != NULL) {
        printf("%s\n", line);
    }
    fclose(file);
}

// Function to write a file line by line
void write_file(char *file_name) {
    FILE *file = fopen(file_name, "w");
    char line[1024];
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    printf("Writing to file %s...\n", file_name);
    while (1) {
        printf("Enter a line: ");
        fgets(line, 1024, stdin);
        if (line[0] == '\0') {
            break;
        }
        fputs(line, file);
        printf(".");
    }
    fclose(file);
}

// Function to delete a file
void delete_file(char *file_name) {
    if (remove(file_name) == -1) {
        perror("Error deleting file");
    }
}

int main() {
    // Create a directory
    if (mkdir("my_directory", 0755) == -1) {
        perror("Error creating directory");
        return 1;
    }

    // Create a file
    char file_name[] = "my_file.txt";
    if (creat(file_name, 0644) == -1) {
        perror("Error creating file");
        return 2;
    }

    // Read the file line by line
    read_file(file_name);

    // Write to the file
    write_file(file_name);

    // Delete the file
    delete_file(file_name);

    // Remove the directory
    if (rmdir("my_directory") == -1) {
        perror("Error deleting directory");
    }

    return 0;
}