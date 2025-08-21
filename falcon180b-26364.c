//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    char *filename;
    int fd, bytes_read;
    char buffer[BUFFER_SIZE];
    char *start_ptr, *end_ptr;
    char *delimiter = "\n";
    char *output_filename = "recovery.txt";

    if (argc!= 3) {
        printf("Usage:./program input_file output_file\n");
        exit(1);
    }

    filename = argv[1];
    fd = open(filename, O_RDONLY);

    if (fd == -1) {
        printf("Error: Failed to open input file.\n");
        exit(1);
    }

    printf("Reading input file...\n");
    start_ptr = buffer;
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE))!= 0) {
        end_ptr = buffer + bytes_read - 1;
        while (start_ptr <= end_ptr) {
            if (*start_ptr == '\0') {
                *start_ptr = '\n';
            }
            start_ptr++;
        }
        write(1, buffer, bytes_read);
    }

    close(fd);

    printf("Recovering data...\n");
    fd = open(output_filename, O_WRONLY | O_CREAT, 0644);

    if (fd == -1) {
        printf("Error: Failed to open output file.\n");
        exit(1);
    }

    start_ptr = buffer;
    while ((bytes_read = read(0, buffer, BUFFER_SIZE))!= 0) {
        end_ptr = buffer + bytes_read - 1;
        while (start_ptr <= end_ptr) {
            if (*start_ptr == '\0' && *(start_ptr + 1)!= '\n') {
                *start_ptr = '\n';
            }
            start_ptr++;
        }
        write(fd, buffer, bytes_read);
    }

    close(fd);

    printf("Recovery complete!\n");
    return 0;
}