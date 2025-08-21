//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 256
#define MAX_FILE_SIZE 1024 * 1024 * 10

// Structure to store file information
typedef struct {
    char name[MAX_NAME_LENGTH];
    long size;
    long lastModified;
} fileInfo_t;

// Function to read file information
fileInfo_t readFileInfo(const char *filename) {
    fileInfo_t fi;
    int fd;

    // Open the file in binary read mode
    fd = open(filename, O_RDONLY, 0);
    if (fd == -1) {
        perror("Error opening file");
        return fi;
    }

    // Read file size
    long fileSize = lseek(fd, 0, SEEK_END);
    if (fileSize == -1) {
        perror("Error seeking file size");
        close(fd);
        return fi;
    }

    // Read file name
    char name[MAX_NAME_LENGTH];
    if (read(fd, name, MAX_NAME_LENGTH) != MAX_NAME_LENGTH) {
        perror("Error reading file name");
        close(fd);
        return fi;
    }

    // Read file last modified time
    struct stat stat;
    fstat(fd, &stat);
    fi.lastModified = stat.st_mtime;

    // Close the file
    close(fd);

    return fi;
}

// Function to write file information
void writeFileInfo(const char *filename, fileInfo_t fi) {
    int fd;

    // Open the file in binary write mode
    fd = open(filename, O_RDWR, 0);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    // Write file size
    long fileSize = lseek(fd, 0, SEEK_END);
    if (fileSize == -1) {
        perror("Error seeking file size");
        close(fd);
        return;
    }

    // Write file name
    char name[MAX_NAME_LENGTH];
    if (write(fd, name, MAX_NAME_LENGTH) != MAX_NAME_LENGTH) {
        perror("Error writing file name");
        close(fd);
        return;
    }

    // Write file last modified time
    struct stat stat;
    fstat(fd, &stat);
    stat.st_mtime = fi.lastModified;
    if (fstat(fd, &stat) == -1) {
        perror("Error updating file last modified time");
        close(fd);
        return;
    }

    // Close the file
    close(fd);
}

int main() {
    // Example usage of file handling functions

    // Read file information for a file
    fileInfo_t fi = readFileInfo("example.txt");
    printf("File name: %s\n", fi.name);
    printf("File size: %ld bytes\n", fi.size);
    printf("Last modified: %ld\n", fi.lastModified);

    // Write file information for a file
    writeFileInfo("example2.txt", fi);

    return 0;
}