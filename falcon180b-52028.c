//Falcon-180B DATASET v1.0 Category: Error handling ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
    int fd;
    char *filename = argv[1];
    char buffer[MAX_LINE_LENGTH];
    int line_count = 0;
    int line_number = 0;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(1);
    }

    // Open the file for reading
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Loop through the file and count the lines
    while ((read(fd, buffer, MAX_LINE_LENGTH)!= 0) && (line_count < MAX_LINE_LENGTH)) {
        if (buffer[0] == '\n') {
            line_count = 0;
            line_number++;
        } else {
            line_count++;
        }
    }

    if (line_count!= 0) {
        fprintf(stderr, "Error: File contains an incomplete line.\n");
        exit(1);
    }

    printf("The file %s contains %d lines.\n", filename, line_number);

    // Close the file
    close(fd);
    return 0;
}