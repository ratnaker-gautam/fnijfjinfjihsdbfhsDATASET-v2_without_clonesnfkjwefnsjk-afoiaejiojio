//GEMINI-pro DATASET v1.0 Category: File handling ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Open a file for reading
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the file line by line and print it to the console
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    // Close the file
    fclose(fp);

    // Open a file for writing
    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write a string to the file
    fprintf(fp, "Hello, world!\n");

    // Close the file
    fclose(fp);

    // Open a file for reading and writing
    fp = fopen("input_output.txt", "r+");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the file line by line and print it to the console
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    // Seek to the beginning of the file
    fseek(fp, 0, SEEK_SET);

    // Write a string to the file
    fprintf(fp, "Hello, world!\n");

    // Close the file
    fclose(fp);

    // Rename a file
    if (rename("input.txt", "input_renamed.txt") != 0) {
        perror("Error renaming file");
        return EXIT_FAILURE;
    }

    // Delete a file
    if (remove("output.txt") != 0) {
        perror("Error deleting file");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}