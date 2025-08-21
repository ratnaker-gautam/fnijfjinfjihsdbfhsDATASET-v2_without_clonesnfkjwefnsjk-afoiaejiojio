//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store file data
typedef struct File {
    char *name;
    char *data;
    int size;
} File;

// Function to read a file from disk
File *read_file(const char *filename) {
    // Open the file in read mode
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    // Allocate memory for the file data
    File *file = malloc(sizeof(File));
    if (file == NULL) {
        fclose(fp);
        return NULL;
    }

    // Read the file data into memory
    file->data = malloc(size);
    if (file->data == NULL) {
        fclose(fp);
        free(file);
        return NULL;
    }
    fread(file->data, 1, size, fp);

    // Close the file
    fclose(fp);

    // Set the file name and size
    file->name = strdup(filename);
    file->size = size;

    // Return the file
    return file;
}

// Function to write a file to disk
int write_file(const File *file) {
    // Open the file in write mode
    FILE *fp = fopen(file->name, "wb");
    if (fp == NULL) {
        return -1;
    }

    // Write the file data to disk
    fwrite(file->data, 1, file->size, fp);

    // Close the file
    fclose(fp);

    // Return 0 on success
    return 0;
}

// Function to recover a file from a damaged disk
File *recover_file(const char *filename) {
    // Read the damaged disk into memory
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    // Get the size of the damaged disk
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    // Allocate memory for the damaged disk data
    char *data = malloc(size);
    if (data == NULL) {
        fclose(fp);
        return NULL;
    }

    // Read the damaged disk data into memory
    fread(data, 1, size, fp);

    // Close the file
    fclose(fp);

    // Search for the file signature in the damaged disk data
    char *signature = "FILE";
    char *found = strstr(data, signature);
    if (found == NULL) {
        return NULL;
    }

    // Get the file size from the damaged disk data
    int offset = found - data + strlen(signature);
    int *file_size = (int *)(data + offset);

    // Allocate memory for the file data
    File *file = malloc(sizeof(File));
    if (file == NULL) {
        free(data);
        return NULL;
    }

    // Read the file data from the damaged disk data
    file->data = malloc(*file_size);
    if (file->data == NULL) {
        free(data);
        free(file);
        return NULL;
    }
    memcpy(file->data, data + offset + 4, *file_size);

    // Set the file name and size
    file->name = strdup(filename);
    file->size = *file_size;

    // Return the file
    return file;
}

int main() {
    // Read a damaged disk into memory
    File *disk = read_file("damaged.disk");
    if (disk == NULL) {
        perror("Error reading damaged disk");
        return EXIT_FAILURE;
    }

    // Recover the file from the damaged disk
    File *file = recover_file("damaged.disk");
    if (file == NULL) {
        perror("Error recovering file");
        return EXIT_FAILURE;
    }

    // Write the recovered file to disk
    int status = write_file(file);
    if (status != 0) {
        perror("Error writing recovered file");
        return EXIT_FAILURE;
    }

    // Print a success message
    printf("File recovered successfully\n");

    // Free the memory allocated for the files
    free(disk->data);
    free(disk->name);
    free(disk);
    free(file->data);
    free(file->name);
    free(file);

    return EXIT_SUCCESS;
}