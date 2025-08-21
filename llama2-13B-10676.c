//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main() {
    char *filename = "unique_file.txt";
    int fd, i;
    off_t pos = 0;
    char buffer[BUFFER_SIZE];

    // Create a new file
    if ((fd = open(filename, O_RDWR | O_CREAT, 0644)) == -1) {
        perror("Error opening file");
        return 1;
    }

    // Write some data to the file
    for (i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = 'a' + (i % 26);
    }
    write(fd, buffer, BUFFER_SIZE);

    // Set the file position to the beginning of the file
    lseek(fd, 0, SEEK_SET);

    // Read the file and print it
    while (read(fd, buffer, BUFFER_SIZE) > 0) {
        printf("%s", buffer);
    }

    // Move the file position to the end of the file
    lseek(fd, 0, SEEK_END);

    // Write some more data to the end of the file
    for (i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = 'z' + (i % 26);
    }
    write(fd, buffer, BUFFER_SIZE);

    // Move the file position back to the beginning of the file
    lseek(fd, 0, SEEK_SET);

    // Read the file again and print it
    while (read(fd, buffer, BUFFER_SIZE) > 0) {
        printf("%s", buffer);
    }

    close(fd);

    return 0;
}