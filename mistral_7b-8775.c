//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FILE_MAGIC 0xDEADBEEF

typedef struct {
    int magic;
    char filename[256];
    off_t file_size;
    char data[1];
} HappyFileHeader;

void print_error(const char *msg) {
    fprintf(stderr, "[Oops!] %s\n", msg);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_error("Usage: happy_recovery <input_file> <output_file>");
        return 1;
    }

    int input_fd = open(argv[1], O_RDONLY);
    if (input_fd < 0) {
        print_error("Could not open input file.");
        return 1;
    }

    HappyFileHeader header;
    ssize_t header_size = read(input_fd, &header, sizeof(header));
    if (header_size != sizeof(header)) {
        print_error("Invalid input file format.");
        close(input_fd);
        return 1;
    }

    if (header.magic != FILE_MAGIC) {
        print_error("Invalid input file format.");
        close(input_fd);
        return 1;
    }

    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_fd < 0) {
        print_error("Could not create output file.");
        close(input_fd);
        return 1;
    }

    ssize_t bytes_read;
    char buffer[4096];

    printf("[Yay!] Recovering %s (%.2f KB)...\n", header.filename, header.file_size / 1024.0);

    off_t file_pos = lseek(input_fd, header.file_size, SEEK_SET);
    if (file_pos < 0) {
        print_error("Error seeking to end of input file.");
        close(input_fd);
        close(output_fd);
        return 1;
    }

    while ((bytes_read = read(input_fd, buffer, sizeof(buffer))) > 0) {
        size_t bytes_written = write(output_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            print_error("Error writing to output file.");
            close(input_fd);
            close(output_fd);
            return 1;
        }

        off_t new_file_pos = lseek(input_fd, file_pos + bytes_read, SEEK_SET);
        if (new_file_pos < 0) {
            print_error("Error seeking to new position in input file.");
            close(input_fd);
            close(output_fd);
            return 1;
        }
    }

    printf("[Hurray!] Recovery completed successfully! :)\n");

    close(input_fd);
    close(output_fd);

    return 0;
}