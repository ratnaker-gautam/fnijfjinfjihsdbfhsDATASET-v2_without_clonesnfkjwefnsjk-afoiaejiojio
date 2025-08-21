//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 4096
#define FILE_NAME "calm_example.txt"

void create_file(void) {
    int fd;
    char buffer[BUFFER_SIZE];

    // Create a new file
    if ((fd = open(FILE_NAME, O_RDWR | O_CREAT, 0666)) == -1) {
        perror("Error creating file");
        return;
    }

    // Write some data to the file
    snprintf(buffer, BUFFER_SIZE, "This is a calm example program\n");
    write(fd, buffer, strlen(buffer));

    // Close the file
    close(fd);
}

void read_file(void) {
    int fd;
    char buffer[BUFFER_SIZE];

    // Open the file in read mode
    if ((fd = open(FILE_NAME, O_RDONLY, 0666)) == -1) {
        perror("Error opening file");
        return;
    }

    // Read data from the file
    read(fd, buffer, BUFFER_SIZE);

    // Print the data
    printf("%s\n", buffer);

    // Close the file
    close(fd);
}

void modify_file(void) {
    int fd;
    char buffer[BUFFER_SIZE];

    // Open the file in write mode
    if ((fd = open(FILE_NAME, O_RDWR, 0666)) == -1) {
        perror("Error opening file");
        return;
    }

    // Read data from the file
    read(fd, buffer, BUFFER_SIZE);

    // Modify the data
    buffer[5] = 'A';

    // Write the modified data back to the file
    write(fd, buffer, strlen(buffer));

    // Close the file
    close(fd);
}

int main(void) {
    create_file();
    read_file();
    modify_file();

    return 0;
}