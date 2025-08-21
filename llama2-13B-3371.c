//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_NAME_LENGTH 256
#define MAX_FILES 10

// Structure to store file information
typedef struct {
    char name[MAX_NAME_LENGTH];
    size_t size;
    time_t modified;
} file_info_t;

// Function to read file information
void read_file_info(file_info_t *info, const char *filename) {
    struct stat stats;
    if (stat(filename, &stats) != 0) {
        perror("Error: Stat failed");
        return;
    }
    info->size = stats.st_size;
    info->modified = stats.st_mtime;
    strcpy(info->name, filename);
}

// Function to write file information
void write_file_info(file_info_t *info, const char *filename) {
    struct stat stats;
    if (stat(filename, &stats) != 0) {
        perror("Error: Stat failed");
        return;
    }
    info->size = stats.st_size;
    info->modified = stats.st_mtime;
    strcpy(info->name, filename);
}

// Function to create a new file
void create_file(const char *filename) {
    int fd;
    if ((fd = open(filename, O_RDWR | O_CREAT, 0644)) == -1) {
        perror("Error: Open failed");
        return;
    }
    close(fd);
}

// Function to delete a file
void delete_file(const char *filename) {
    if (unlink(filename) == -1) {
        perror("Error: Unlink failed");
        return;
    }
}

// Function to print file information
void print_file_info(file_info_t *info) {
    printf("File: %s\n", info->name);
    printf("Size: %zu\n", info->size);
    printf("Modified: %s\n", ctime(&info->modified));
}

int main() {
    // Array to store file information
    file_info_t files[MAX_FILES];
    int i;

    // Create some files
    for (i = 0; i < MAX_FILES; i++) {
        char filename[MAX_NAME_LENGTH];
        sprintf(filename, "file%d.txt", i);
        create_file(filename);
        read_file_info(&files[i], filename);
    }

    // Delete some files
    for (i = 0; i < MAX_FILES / 2; i++) {
        char filename[MAX_NAME_LENGTH];
        sprintf(filename, "file%d.txt", i);
        delete_file(filename);
    }

    // Print file information
    for (i = 0; i < MAX_FILES; i++) {
        print_file_info(&files[i]);
    }

    return 0;
}