//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>

int main(int argc, char **argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Open the input file for reading
    int input_fd = open(argv[1], O_RDONLY);
    if (input_fd == -1) {
        perror("open");
        return 1;
    }

    // Get the size of the input file
    struct stat input_stat;
    if (fstat(input_fd, &input_stat) == -1) {
        perror("fstat");
        return 1;
    }
    off_t input_size = input_stat.st_size;

    // Map the input file into memory
    void *input_data = mmap(NULL, input_size, PROT_READ, MAP_SHARED, input_fd, 0);
    if (input_data == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    // Open the output file for writing
    int output_fd = open(argv[2], O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (output_fd == -1) {
        perror("open");
        return 1;
    }

    // Copy the data from the input file to the output file
    ssize_t bytes_written = write(output_fd, input_data, input_size);
    if (bytes_written!= input_size) {
        perror("write");
        return 1;
    }

    // Unmap the input file from memory
    if (munmap(input_data, input_size) == -1) {
        perror("munmap");
        return 1;
    }

    // Close the input and output files
    if (close(input_fd) == -1) {
        perror("close");
        return 1;
    }
    if (close(output_fd) == -1) {
        perror("close");
        return 1;
    }

    return 0;
}