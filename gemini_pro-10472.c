//GEMINI-pro DATASET v1.0 Category: File handling ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a new file
int create_file(char *filename) {
    FILE *fp;
    fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error while creating file");
        return -1;
    }
    fclose(fp);
    return 0;
}

// Function to open an existing file
int open_file(char *filename) {
    FILE *fp;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error while opening file");
        return -1;
    }
    fclose(fp);
    return 0;
}

// Function to read data from a file
int read_file(char *filename) {
    FILE *fp;
    char buffer[1024];
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error while reading file");
        return -1;
    }
    while (fgets(buffer, 1024, fp) != NULL) {
        printf("%s", buffer);
    }
    fclose(fp);
    return 0;
}

// Function to write data to a file
int write_file(char *filename, char *data) {
    FILE *fp;
    fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error while writing file");
        return -1;
    }
    fprintf(fp, "%s", data);
    fclose(fp);
    return 0;
}

// Function to append data to a file
int append_file(char *filename, char *data) {
    FILE *fp;
    fp = fopen(filename, "a");
    if (fp == NULL) {
        perror("Error while appending file");
        return -1;
    }
    fprintf(fp, "%s", data);
    fclose(fp);
    return 0;
}

// Function to delete a file
int delete_file(char *filename) {
    if (remove(filename) == 0) {
        return 0;
    } else {
        perror("Error while deleting file");
        return -1;
    }
}

// Function to rename a file
int rename_file(char *oldname, char *newname) {
    if (rename(oldname, newname) == 0) {
        return 0;
    } else {
        perror("Error while renaming file");
        return -1;
    }
}

// Function to get the file size
int get_file_size(char *filename) {
    FILE *fp;
    long int size;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error while getting file size");
        return -1;
    }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fclose(fp);
    return size;
}

int main() {
    char filename[] = "test.txt";
    char data[] = "Hello, world!";
    int ret;

    // Create a new file
    ret = create_file(filename);
    if (ret != 0) {
        return -1;
    }

    // Open an existing file
    ret = open_file(filename);
    if (ret != 0) {
        return -1;
    }

    // Read data from a file
    ret = read_file(filename);
    if (ret != 0) {
        return -1;
    }

    // Write data to a file
    ret = write_file(filename, data);
    if (ret != 0) {
        return -1;
    }

    // Append data to a file
    ret = append_file(filename, data);
    if (ret != 0) {
        return -1;
    }

    // Delete a file
    ret = delete_file(filename);
    if (ret != 0) {
        return -1;
    }

    // Rename a file
    ret = rename_file("test.txt", "new_test.txt");
    if (ret != 0) {
        return -1;
    }

    // Get the file size
    ret = get_file_size("new_test.txt");
    if (ret == -1) {
        return -1;
    }
    printf("File size: %ld bytes\n", ret);

    return 0;
}