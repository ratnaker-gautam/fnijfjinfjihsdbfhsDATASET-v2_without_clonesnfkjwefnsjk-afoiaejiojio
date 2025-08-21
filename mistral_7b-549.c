//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_INPUT_SIZE 1024
#define MAX_LINE_SIZE 512
#define ARRAY_SIZE 10

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void print_usage() {
    printf("Usage: %s <source_file> <destination_directory>\n", __FILE__);
}

int main(int argc, char *argv[]) {

    if (argc != 3) {
        print_usage();
        exit(EXIT_FAILURE);
    }

    char src_file[MAX_INPUT_SIZE];
    strcpy(src_file, argv[1]);

    char dest_dir[MAX_INPUT_SIZE];
    strcpy(dest_dir, argv[2]);

    int src_file_fd = open(src_file, O_RDONLY);

    if (src_file_fd < 0) {
        fprintf(stderr, "Error: Could not open source file '%s'\n", src_file);
        die("open");
    }

    struct stat st;
    if (stat(src_file, &st) < 0) {
        fprintf(stderr, "Error: Could not get file stats for '%s'\n", src_file);
        close(src_file_fd);
        die("stat");
    }

    char dest_file[MAX_INPUT_SIZE];
    snprintf(dest_file, MAX_INPUT_SIZE, "%s/%s", dest_dir, basename(src_file));

    int dest_file_fd = open(dest_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (dest_file_fd < 0) {
        fprintf(stderr, "Error: Could not open destination file '%s'\n", dest_file);
        close(src_file_fd);
        die("open");
    }

    char line[MAX_LINE_SIZE];
    int read_bytes;

    while ((read_bytes = read(src_file_fd, line, MAX_LINE_SIZE)) > 0) {
        if (write(dest_file_fd, line, read_bytes) < 0) {
            fprintf(stderr, "Error: Could not write to destination file '%s'\n", dest_file);
            close(src_file_fd);
            close(dest_file_fd);
            die("write");
        }
    }

    if (read_bytes < 0) {
        fprintf(stderr, "Error: Could not read from source file '%s'\n", src_file);
        close(dest_file_fd);
        die("read");
    }

    close(src_file_fd);
    close(dest_file_fd);

    printf("File copied successfully from '%s' to '%s'\n", src_file, dest_file);

    char cmd[MAX_INPUT_SIZE];
    snprintf(cmd, MAX_INPUT_SIZE, "rm %s", src_file);
    system(cmd);

    return EXIT_SUCCESS;
}