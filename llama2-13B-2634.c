//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_PATH 1024
#define MAX_BUFFER 4096

// Structure to store file information
typedef struct {
    char name[MAX_PATH];
    size_t size;
    off_t offset;
} file_info_t;

// Function to get file information
file_info_t get_file_info(const char *path) {
    struct stat filestat;
    char buffer[MAX_BUFFER];

    // Stat the file to get its size and permissions
    if (stat(path, &filestat) == 0) {
        // Get the file name and size
        strcpy(buffer, path);
        buffer[strcspn(buffer, "/")] = 0; // Remove the directory path
        size_t size = filestat.st_size;

        // Get the file offset
        off_t offset = lseek(filestat.st_ino, 0, SEEK_CUR);
        if (offset == (off_t)-1) {
            perror("lseek");
            return (file_info_t) {0, 0, 0};
        }

        return (file_info_t) {
            .name = buffer,
            .size = size,
            .offset = offset
        };
    } else {
        perror("stat");
        return (file_info_t) {0, 0, 0};
    }
}

int main() {
    // Example usage of file handling functions
    char path[MAX_PATH];
    file_info_t file_info;

    // Open a file for reading
    if (open("example.txt", O_RDONLY, 0644) == 0) {
        // Get the file information
        file_info = get_file_info("example.txt");
        printf("File name: %s\n", file_info.name);
        printf("File size: %zu\n", file_info.size);
        printf("File offset: %ld\n", file_info.offset);

        // Read from the file
        char buffer[MAX_BUFFER];
        read(fileno(stdin), buffer, MAX_BUFFER);
        printf("Contents of file: %s\n", buffer);
    } else {
        perror("open");
    }

    return 0;
}