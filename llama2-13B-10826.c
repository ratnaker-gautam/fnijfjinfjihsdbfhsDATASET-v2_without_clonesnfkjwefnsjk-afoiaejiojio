//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <utime.h>

#define MAX_BUFFER_SIZE 1024

// Structure to hold the file metadata
typedef struct {
    char *name;
    size_t size;
    time_t modify_time;
} file_metadata_t;

// Function to read the file metadata
file_metadata_t read_file_metadata(int fd) {
    file_metadata_t meta;
    struct stat stat_buf;

    // Stat the file to get its size and modify time
    if (fstat(fd, &stat_buf) == 0) {
        meta.size = stat_buf.st_size;
        meta.modify_time = stat_buf.st_mtime;
    } else {
        perror("fstat");
        exit(EXIT_FAILURE);
    }

    // Read the file name
    char buffer[MAX_BUFFER_SIZE];
    if (read(fd, buffer, MAX_BUFFER_SIZE) == MAX_BUFFER_SIZE) {
        meta.name = buffer;
    } else {
        perror("read");
        exit(EXIT_FAILURE);
    }

    return meta;
}

// Function to set the file metadata
void set_file_metadata(int fd, file_metadata_t meta) {
    struct utimbuf ut;

    ut.actime = meta.modify_time;
    ut.modtime = meta.modify_time;

    if (utime(NULL, &ut) == -1) {
        perror("utime");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    // Check if the program was given any arguments
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the file and read its metadata
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    file_metadata_t meta = read_file_metadata(fd);

    // Print the file metadata
    printf("File: %s\n", meta.name);
    printf("Size: %zu\n", meta.size);
    printf("Modify Time: %s\n", ctime(&meta.modify_time));

    // Set the file metadata
    set_file_metadata(fd, meta);

    // Close the file
    close(fd);

    return 0;
}