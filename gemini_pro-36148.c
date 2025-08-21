//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define BUFSIZE 1024

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
        exit(1);
    }

    int srcfd, dstfd;
    char buf[BUFSIZE];
    ssize_t nread;

    // Open the source file
    srcfd = open(argv[1], O_RDONLY);
    if (srcfd == -1) {
        perror("open");
        exit(1);
    }

    // Create the destination file
    dstfd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dstfd == -1) {
        perror("open");
        exit(1);
    }

    // Copy the data from the source to the destination
    while ((nread = read(srcfd, buf, BUFSIZE)) > 0) {
        if (write(dstfd, buf, nread) == -1) {
            perror("write");
            exit(1);
        }
    }

    if (nread == -1) {
        perror("read");
        exit(1);
    }

    // Close the files
    close(srcfd);
    close(dstfd);

    // Get the current time
    time_t now = time(NULL);

    // Print a message to the user
    printf("File '%s' backed up to '%s' at %s\n", argv[1], argv[2], ctime(&now));

    return 0;
}