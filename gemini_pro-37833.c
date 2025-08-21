//GEMINI-pro DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a new file
int create_file(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return -1;
    }
    fprintf(fp, "This is a new file.\n");
    fclose(fp);
    return 0;
}

// Function to open an existing file
int open_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
    fclose(fp);
    return 0;
}

// Function to write to a file
int write_to_file(const char *filename, const char *data) {
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        return -1;
    }
    fprintf(fp, "%s", data);
    fclose(fp);
    return 0;
}

// Function to read from a file
int read_from_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
    fclose(fp);
    return 0;
}

// Function to copy a file
int copy_file(const char *src_filename, const char *dest_filename) {
    FILE *src_fp = fopen(src_filename, "r");
    if (src_fp == NULL) {
        return -1;
    }
    FILE *dest_fp = fopen(dest_filename, "w");
    if (dest_fp == NULL) {
        fclose(src_fp);
        return -1;
    }
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), src_fp) != NULL) {
        fputs(buffer, dest_fp);
    }
    fclose(src_fp);
    fclose(dest_fp);
    return 0;
}

// Function to delete a file
int delete_file(const char *filename) {
    if (remove(filename) == 0) {
        return 0;
    } else {
        return -1;
    }
}

int main() {
    // Create a new file
    create_file("new_file.txt");

    // Open an existing file
    open_file("new_file.txt");

    // Write to a file
    write_to_file("new_file.txt", "This is a new line.\n");

    // Read from a file
    read_from_file("new_file.txt");

    // Copy a file
    copy_file("new_file.txt", "copy_of_new_file.txt");

    // Delete a file
    delete_file("new_file.txt");

    return 0;
}