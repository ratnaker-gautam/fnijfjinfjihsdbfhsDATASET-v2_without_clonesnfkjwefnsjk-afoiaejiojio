//GEMINI-pro DATASET v1.0 Category: File handling ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a new file
int create_file(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }
    fclose(fp);
    return 0;
}

// Function to write data to a file
int write_to_file(const char *filename, const char *data) {
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }
    fprintf(fp, "%s\n", data);
    fclose(fp);
    return 0;
}

// Function to read data from a file
char *read_from_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }
    char *buffer = NULL;
    size_t len = 0;
    getline(&buffer, &len, fp);
    fclose(fp);
    return buffer;
}

// Function to delete a file
int delete_file(const char *filename) {
    if (remove(filename) == 0) {
        return 0;
    } else {
        perror("Error deleting file");
        return -1;
    }
}

int main() {
    // Create a new file
    if (create_file("test.txt") == -1) {
        return -1;
    }

    // Write data to the file
    if (write_to_file("test.txt", "Hello, world!") == -1) {
        return -1;
    }

    // Read data from the file
    char *data = read_from_file("test.txt");
    if (data == NULL) {
        return -1;
    }

    // Print the data
    printf("%s", data);
    free(data);

    // Delete the file
    if (delete_file("test.txt") == -1) {
        return -1;
    }

    return 0;
}