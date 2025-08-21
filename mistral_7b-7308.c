//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_FILE_SIZE 1024 * 1024
#define BUFFER_SIZE 256
#define FILE_NAME "paranoid_file.txt"

int main() {
    int fd, ret;
    char buffer[BUFFER_SIZE];
    struct stat file_stat;

    // Check if the file already exists, if so, exit with an error message
    if (access(FILE_NAME, F_OK) == 0) {
        printf("Error: File %s already exists.\n", FILE_NAME);
        exit(1);
    }

    // Create a new file with specified permissions
    fd = open(FILE_NAME, O_CREAT | O_EXCL | O_WRONLY, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd < 0) {
        perror("Error opening file:");
        exit(1);
    }

    // Write to the file, checking for errors after each write
    while (1) {
        printf("Enter text to write to the file (or type 'quit' to exit):\n");
        fgets(buffer, BUFFER_SIZE, stdin);

        if (strncmp(buffer, "quit\n", 5) == 0) {
            break;
        }

        ret = write(fd, buffer, strlen(buffer));
        if (ret < 0) {
            perror("Error writing to file:");
            close(fd);
            exit(1);
        }
    }

    // Check the file size after writing
    if (fstat(fd, &file_stat) < 0) {
        perror("Error getting file size:");
        close(fd);
        exit(1);
    }

    if (file_stat.st_size > MAX_FILE_SIZE) {
        printf("Error: File size exceeded limit.\n");
        close(fd);
        exit(1);
    }

    // Close the file and remove it if its size is less than or equal to MAX_FILE_SIZE
    ret = close(fd);
    if (ret < 0) {
        perror("Error closing file:");
        exit(1);
    }

    if (unlink(FILE_NAME) < 0) {
        perror("Error deleting file:");
        exit(1);
    }

    printf("File created and written to successfully.\n");

    return 0;
}