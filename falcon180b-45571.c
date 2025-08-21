//Falcon-180B DATASET v1.0 Category: File handling ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main() {
    char buffer[BUFFER_SIZE];
    int fd;
    int bytes_read;
    char *filename = "example.txt";
    int mode = O_RDWR | O_CREAT;
    off_t offset = 0;

    // Open file for reading and writing
    fd = open(filename, mode, 0644);
    if (fd == -1) {
        perror("Error opening file");
        exit(1);
    }

    // Write some data to the file
    strcpy(buffer, "This is an example file created by Linus Torvalds.\n");
    bytes_read = write(fd, buffer, strlen(buffer));
    if (bytes_read == -1) {
        perror("Error writing to file");
        exit(1);
    }

    // Seek to the beginning of the file
    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("Error seeking in file");
        exit(1);
    }

    // Read the data back from the file
    bytes_read = read(fd, buffer, BUFFER_SIZE);
    if (bytes_read == -1) {
        perror("Error reading from file");
        exit(1);
    }

    // Print the data to the console
    printf("File contents:\n%s", buffer);

    // Close the file
    if (close(fd) == -1) {
        perror("Error closing file");
        exit(1);
    }

    return 0;
}