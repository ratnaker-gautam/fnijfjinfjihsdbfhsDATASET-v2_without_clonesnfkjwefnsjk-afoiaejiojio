//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10
#define MAX_LINE_LENGTH 256

void create_file(char *filename) {
    int fd;
    char buffer[MAX_LINE_LENGTH];
    struct timespec ts;

    // Create a new file
    if ((fd = open(filename, O_RDWR | O_CREAT, 0644)) == -1) {
        perror("Error creating file");
        return;
    }

    // Write some random data to the file
    for (int i = 0; i < 10; i++) {
        snprintf(buffer, MAX_LINE_LENGTH, "This is line %d", i);
        if (write(fd, buffer, strlen(buffer)) == -1) {
            perror("Error writing to file");
            break;
        }
    }

    // Set the file's last modification time to the current time
    clock_gettime(CLOCK_MONOTONIC, &ts);
    ts.tv_sec = time(NULL);
    if (utime(filename, &ts) == -1) {
        perror("Error setting file timestamps");
    }

    // Close the file
    close(fd);
}

int main() {
    char *filename = "my_unique_file.txt";
    create_file(filename);

    // Open the file in append mode and write some more data
    int fd = open(filename, O_RDWR | O_APPEND, 0644);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    char buffer[MAX_LINE_LENGTH];
    snprintf(buffer, MAX_LINE_LENGTH, "This is an append operation");
    if (write(fd, buffer, strlen(buffer)) == -1) {
        perror("Error writing to file");
    }

    // Close the file
    close(fd);

    // Check the file's size and last modification time
    struct stat stat_info;
    stat(filename, &stat_info);
    printf("File size: %ld\n", stat_info.st_size);
    printf("Last modification time: %s\n", ctime(&stat_info.st_mtime));

    return 0;
}