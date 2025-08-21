//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 4096

// Function to compare two files and return the number of differences found
int compare_files(int fd1, int fd2) {
    int num_diffs = 0;
    char buf1[BUF_SIZE], buf2[BUF_SIZE];

    while (1) {
        // Read from both files
        ssize_t n1 = read(fd1, buf1, BUF_SIZE);
        ssize_t n2 = read(fd2, buf2, BUF_SIZE);

        // Check for errors
        if (n1 < 0 || n2 < 0) {
            perror("read");
            exit(1);
        }

        // Check if either file has reached the end
        if (n1 == 0 || n2 == 0) {
            break;
        }

        // Compare the buffers
        for (int i = 0; i < n1 && i < n2; i++) {
            if (buf1[i] != buf2[i]) {
                num_diffs++;
            }
        }
    }

    return num_diffs;
}

// Function to synchronize two files by copying the contents of the first file to the second file
void sync_files(int fd1, int fd2) {
    char buf[BUF_SIZE];
    ssize_t n;

    // Seek to the beginning of the second file
    if (lseek(fd2, 0, SEEK_SET) < 0) {
        perror("lseek");
        exit(1);
    }

    // Copy the contents of the first file to the second file
    while ((n = read(fd1, buf, BUF_SIZE)) > 0) {
        if (write(fd2, buf, n) < 0) {
            perror("write");
            exit(1);
        }
    }

    // Check for errors
    if (n < 0) {
        perror("read");
        exit(1);
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s file1 file2\n", argv[0]);
        exit(1);
    }

    // Open the two files
    int fd1 = open(argv[1], O_RDONLY);
    if (fd1 < 0) {
        perror("open");
        exit(1);
    }

    int fd2 = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd2 < 0) {
        perror("open");
        exit(1);
    }

    // Compare the two files
    int num_diffs = compare_files(fd1, fd2);

    // Print the number of differences found
    printf("Number of differences: %d\n", num_diffs);

    // If there are any differences, synchronize the two files
    if (num_diffs > 0) {
        sync_files(fd1, fd2);
    }

    // Close the files
    close(fd1);
    close(fd2);

    return 0;
}