//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define BUFSIZ 1024

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <source file> <backup file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the source file for reading
    int fd_src = open(argv[1], O_RDONLY);
    if (fd_src == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Get the size of the source file
    struct stat statbuf;
    if (fstat(fd_src, &statbuf) == -1) {
        perror("fstat");
        return EXIT_FAILURE;
    }

    // Create the backup file
    int fd_dst = open(argv[2], O_WRONLY | O_CREAT, 0644);
    if (fd_dst == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Copy the source file to the backup file
    char buf[BUFSIZ];
    ssize_t bytes_read;
    while ((bytes_read = read(fd_src, buf, BUFSIZ)) > 0) {
        if (write(fd_dst, buf, bytes_read) != bytes_read) {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    if (bytes_read == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Close the source file and the backup file
    close(fd_src);
    close(fd_dst);

    // Get the current time and date
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    // Create a timestamp string
    char timestamp[BUFSIZ];
    strftime(timestamp, BUFSIZ, "%Y-%m-%d %H:%M:%S", tm);

    // Print the backup file name and the timestamp
    printf("Backup file: %s\n", argv[2]);
    printf("Timestamp: %s\n", timestamp);

    return EXIT_SUCCESS;
}