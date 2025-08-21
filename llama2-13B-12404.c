//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

int main() {
    // Example 1: Reading and Writing to a File
    char filename[] = "example1.txt";
    int fd;

    // Create the file if it doesn't exist
    if (access(filename, F_OK) == -1) {
        if (creat(filename, 0666) == -1) {
            perror("Error creating file");
            return 1;
        }
    }

    // Open the file in write mode
    fd = open(filename, O_RDWR | O_CREAT, 0666);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Write some data to the file
    char data[] = "This is an example of writing to a file.";
    write(fd, data, strlen(data));

    // Flush the data to disk
    fsync(fd);

    // Close the file
    close(fd);

    // Example 2: Reading from a File
    char buffer[1024];
    int bytes_read;

    // Open the file in read mode
    fd = open(filename, O_RDONLY, 0666);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Read from the file
    bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        perror("Error reading from file");
        return 1;
    }

    // Print the data read from the file
    printf("Data read from file: %s\n", buffer);

    // Close the file
    close(fd);

    // Example 3: Handling File Descriptors
    int fd1, fd2;

    // Open two files
    fd1 = open("file1.txt", O_RDONLY, 0666);
    if (fd1 == -1) {
        perror("Error opening file 1");
        return 1;
    }

    fd2 = open("file2.txt", O_WRONLY | O_CREAT, 0666);
    if (fd2 == -1) {
        perror("Error opening file 2");
        return 1;
    }

    // Read from file 1 and write to file 2
    char buffer1[1024];
    int bytes_read1;

    // Read from file 1
    bytes_read1 = read(fd1, buffer1, sizeof(buffer1));
    if (bytes_read1 == -1) {
        perror("Error reading from file 1");
        return 1;
    }

    // Write to file 2
    write(fd2, buffer1, bytes_read1);

    // Close file descriptors
    close(fd1);
    close(fd2);

    return 0;
}