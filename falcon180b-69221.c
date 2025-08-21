//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size in bytes

// Struct to store file header information
typedef struct {
    char magic_number[4]; // Magic number to identify file type
    int file_size; // File size in bytes
    char file_name[100]; // File name
} FileHeader;

// Function to read a file header from a file
bool read_file_header(FILE *fp, FileHeader *file_header) {
    if (fread(file_header, sizeof(FileHeader), 1, fp)!= 1) {
        printf("Error reading file header\n");
        return false;
    }

    if (strncmp(file_header->magic_number, "FILE", 4)!= 0) {
        printf("Invalid file type\n");
        return false;
    }

    return true;
}

// Function to recover deleted files
void recover_deleted_files(char *path) {
    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }

    FileHeader file_header;
    while (fseek(fp, 0, SEEK_SET) == 0) {
        if (!read_file_header(fp, &file_header)) {
            continue;
        }

        printf("File name: %s\n", file_header.file_name);
        printf("File size: %d bytes\n\n", file_header.file_size);

        char *buffer = malloc(file_header.file_size);
        if (buffer == NULL) {
            printf("Error allocating memory\n");
            continue;
        }

        if (fread(buffer, file_header.file_size, 1, fp)!= 1) {
            printf("Error reading file data\n");
            free(buffer);
            continue;
        }

        printf("File data:\n");
        for (int i = 0; i < file_header.file_size; i++) {
            if (isprint(buffer[i])) {
                printf("%c", buffer[i]);
            } else {
                printf(". ");
            }
        }
        printf("\n");

        free(buffer);
    }

    fclose(fp);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    recover_deleted_files(argv[1]);

    return 0;
}