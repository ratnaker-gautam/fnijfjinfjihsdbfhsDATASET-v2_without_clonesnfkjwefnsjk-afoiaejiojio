//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int main()
{
    // Code to backup a file in C
    char filename[100];
    int fd, bytes_read, bytes_written;
    char buffer[100];

    // Get the name of the file to backup
    printf("Enter the name of the file to backup: ");
    fgets(filename, sizeof(filename), stdin);

    // Open the file to be backed up
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        exit(1);
    }

    // Read the contents of the file into a buffer
    bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        perror("Error reading file");
        exit(1);
    }

    // Close the file being backed up
    close(fd);

    // Open a new file to write the backup to
    fd = open("backup.txt", O_CREAT | O_WRONLY, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        perror("Error opening backup file");
        exit(1);
    }

    // Write the contents of the buffer to the backup file
    bytes_written = write(fd, buffer, bytes_read);
    if (bytes_written == -1) {
        perror("Error writing to backup file");
        exit(1);
    }

    // Close the backup file
    close(fd);

    // Print a success message
    printf("File backup completed successfully!\n");

    return 0;
}