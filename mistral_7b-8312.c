//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FILE_MODE (S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)

int main(void) {
    int fd, ch;
    char filename[20] = "example.txt";
    char buffer[100];
    mode_t old_mask;

    printf("\n***** Welcome to the File Handling Program *****\n\n");

    // Save the current file creation mask
    old_mask = umask(0);

    // Open the file in read-write mode
    fd = open(filename, O_RDWR);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    printf("File opened successfully.\n");

    // Display the file contents
    printf("Contents of the file:\n");
    while ((ch = getc(fd)) != EOF) {
        putchar(ch);
    }

    printf("\nEnter some text to write to the file: ");
    fgets(buffer, sizeof(buffer), stdin);

    // Write the data to the file
    if (write(fd, buffer, strlen(buffer)) < 0) {
        perror("Error writing to file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Data written to the file successfully.\n");

    // Close the file
    close(fd);

    // Restore the original file creation mask
    umask(old_mask);

    // Create the file if it doesn't exist
    if (access(filename, F_OK) == -1) {
        int rc = mkdir(filename, FILE_MODE);
        if (rc < 0) {
            perror("Error creating directory");
            exit(EXIT_FAILURE);
        }
        printf("Directory created successfully.\n");
    }

    printf("***** File Handling Program Complete *****\n");

    return EXIT_SUCCESS;
}