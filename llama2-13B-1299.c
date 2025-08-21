//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_SIZE 1024 * 1024
#define MAX_PATH 1024

// Structure to store file information
typedef struct {
    char *name;
    size_t size;
    off_t offset;
} file_info_t;

// Function to read a file and store its contents in a buffer
size_t read_file(const char *path, char *buffer, size_t size) {
    FILE *file = fopen(path, "rb");
    if (!file) {
        perror("Failed to open file");
        return 0;
    }

    size_t bytes_read = 0;
    while (bytes_read < size) {
        size_t read = fread(buffer + bytes_read, 1, size - bytes_read, file);
        if (read == 0) {
            break;
        }
        bytes_read += read;
    }

    fclose(file);
    return bytes_read;
}

// Function to write a file and handle errors
size_t write_file(const char *path, const char *buffer, size_t size) {
    FILE *file = fopen(path, "wb");
    if (!file) {
        perror("Failed to open file");
        return 0;
    }

    size_t bytes_written = 0;
    while (bytes_written < size) {
        size_t written = fwrite(buffer + bytes_written, 1, size - bytes_written, file);
        if (written == 0) {
            break;
        }
        bytes_written += written;
    }

    fclose(file);
    return bytes_written;
}

// Function to create a directory and all its parent directories if they don't exist
int mkdirs(const char *path) {
    char *cptr = path;
    while (*cptr != '\0') {
        if (*cptr == '/') {
            // Create parent directory
            if (mkdir(cptr, 0755) != 0) {
                perror("Failed to create directory");
                return 1;
            }
        }
        cptr++;
    }
    return 0;
}

int main() {
    // Create a directory for storing file information
    if (mkdirs("file_info") != 0) {
        perror("Failed to create directory");
        return 1;
    }

    // Open a file and read its contents
    char buffer[MAX_FILE_SIZE];
    size_t bytes_read = read_file("example.txt", buffer, MAX_FILE_SIZE);
    if (bytes_read == 0) {
        perror("Failed to read file");
        return 1;
    }

    // Print the contents of the file
    printf("File contents: %s\n", buffer);

    // Create a new file and write some contents
    char *new_contents = "This is a new file\n";
    size_t bytes_written = write_file("new_file.txt", new_contents, strlen(new_contents));
    if (bytes_written == 0) {
        perror("Failed to write file");
        return 1;
    }

    // Print the file information
    file_info_t file_info;
    file_info.name = "example.txt";
    file_info.size = bytes_read;
    file_info.offset = 0;
    printf("File information: %s (%zu bytes, %zu bytes)\n", file_info.name, file_info.size, file_info.offset);

    // Create a new directory and store the file information in it
    char directory[MAX_PATH];
    snprintf(directory, MAX_PATH, "%s/%s", "file_info", file_info.name);
    if (mkdir(directory, 0755) != 0) {
        perror("Failed to create directory");
        return 1;
    }

    // Store the file information in the directory
    file_info_t *file_info_ptr = &file_info;
    size_t written = write_file(directory, file_info_ptr, sizeof(file_info_t));
    if (written == 0) {
        perror("Failed to write file information");
        return 1;
    }

    // Print the file information again
    printf("File information: %s (%zu bytes, %zu bytes)\n", file_info.name, file_info.size, file_info.offset);

    return 0;
}