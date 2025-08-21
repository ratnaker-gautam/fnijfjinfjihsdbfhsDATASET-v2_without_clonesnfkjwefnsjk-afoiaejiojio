//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_BUF_SIZE 4096

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        return EXIT_FAILURE;
    }

    printf("File: %s\n", argv[1]);
    printf("Size: %ld bytes\n", st.st_size);
    printf("Last modified: %s", ctime(&st.st_mtime));

    char buf[MAX_BUF_SIZE];
    ssize_t n;

    // Read the first 4096 bytes of the file
    n = read(fd, buf, MAX_BUF_SIZE);
    if (n == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Search for the "creation date" metadata in the file
    char *ptr = strstr(buf, "creation date");
    if (ptr != NULL) {
        // Find the start of the date string
        ptr += strlen("creation date");

        // Find the end of the date string
        char *end = strchr(ptr, ';');
        if (end == NULL) {
            end = ptr + strlen(ptr);
        }

        // Print the date string
        printf("Creation date: ");
        fwrite(ptr, 1, end - ptr, stdout);
        printf("\n");
    }

    // Close the file
    if (close(fd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}