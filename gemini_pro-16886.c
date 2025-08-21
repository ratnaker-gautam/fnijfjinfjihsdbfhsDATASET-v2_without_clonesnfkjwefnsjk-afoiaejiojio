//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store file data
typedef struct FileData {
    char *filename;
    int filesize;
    char *data;
} FileData;

// Function to read a file into memory
FileData *read_file(char *filename) {
    FILE *fp;
    FileData *filedata = malloc(sizeof(FileData));

    // Open the file in binary mode
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    filedata->filesize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    // Allocate memory for the file data
    filedata->data = malloc(filedata->filesize);
    if (filedata->data == NULL) {
        perror("Error allocating memory");
        fclose(fp);
        free(filedata);
        return NULL;
    }

    // Read the file data into memory
    fread(filedata->data, 1, filedata->filesize, fp);

    // Close the file
    fclose(fp);

    // Store the filename
    filedata->filename = strdup(filename);

    return filedata;
}

// Function to write a file from memory
int write_file(FileData *filedata) {
    FILE *fp;

    // Open the file in binary mode
    fp = fopen(filedata->filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Write the file data to disk
    fwrite(filedata->data, 1, filedata->filesize, fp);

    // Close the file
    fclose(fp);

    return 0;
}

// Function to recover files from a damaged disk
int recover_files(char *diskname) {
    FILE *fp;
    char *buffer;
    int buffer_size = 1024;
    int file_count = 0;

    // Open the disk image in read-only mode
    fp = fopen(diskname, "rb");
    if (fp == NULL) {
        perror("Error opening disk image");
        return -1;
    }

    // Allocate memory for the buffer
    buffer = malloc(buffer_size);
    if (buffer == NULL) {
        perror("Error allocating memory");
        fclose(fp);
        return -1;
    }

    // Read the disk image into the buffer
    while (fread(buffer, 1, buffer_size, fp) > 0) {
        // Search for the file signature
        char *file_signature = "FILE";
        char *ptr = buffer;
        while ((ptr = strstr(ptr, file_signature)) != NULL) {
            // Get the file size
            int *filesize = (int *)(ptr + 4);

            // Allocate memory for the file data
            FileData *filedata = malloc(sizeof(FileData));
            filedata->filesize = *filesize;
            filedata->data = malloc(filedata->filesize);
            if (filedata->data == NULL) {
                perror("Error allocating memory");
                fclose(fp);
                free(buffer);
                free(filedata);
                return -1;
            }

            // Copy the file data into the filedata structure
            memcpy(filedata->data, ptr + 8, filedata->filesize);

            // Store the filename
            filedata->filename = malloc(strlen(ptr + filedata->filesize + 8) + 1);
            strcpy(filedata->filename, ptr + filedata->filesize + 8);

            // Write the file to disk
            write_file(filedata);

            // Increment the file count
            file_count++;

            // Advance the pointer
            ptr += filedata->filesize + 8 + strlen(filedata->filename) + 1;
        }
    }

    // Close the disk image
    fclose(fp);

    // Free the buffer
    free(buffer);

    return file_count;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <disk image>\n", argv[0]);
        return 1;
    }

    // Recover the files from the disk image
    int file_count = recover_files(argv[1]);

    if (file_count == -1) {
        printf("Error recovering files\n");
        return 1;
    }

    printf("%d files recovered\n", file_count);

    return 0;
}