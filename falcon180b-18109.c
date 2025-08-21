//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

#define BUFFER_SIZE 1024

struct file_header {
    char magic_number[4];
    int file_size;
};

int main() {
    char *file_name = "test.txt";
    int file_descriptor;
    int file_size;
    char buffer[BUFFER_SIZE];
    struct file_header header;

    // Open file in read mode
    file_descriptor = open(file_name, O_RDONLY);
    if(file_descriptor == -1) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read file header
    read(file_descriptor, &header, sizeof(header));

    // Check if file is corrupted
    if(strncmp(header.magic_number, "DATA", 4)!= 0) {
        printf("File is corrupted.\n");
        exit(1);
    }

    // Read file content
    file_size = header.file_size;
    while(file_size > 0) {
        int bytes_read = read(file_descriptor, buffer, BUFFER_SIZE);
        if(bytes_read == -1) {
            printf("Error reading file.\n");
            exit(1);
        }
        printf("%s", buffer);
        file_size -= bytes_read;
    }

    // Close file
    close(file_descriptor);
    return 0;
}