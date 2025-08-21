//GEMINI-pro DATASET v1.0 Category: File handling ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// A struct to represent a file descriptor
typedef struct file_desc {
    FILE *fp;
    char *filename;
} file_desc_t;

// A function to open a file
file_desc_t *open_file(const char *filename, const char *mode) {
    file_desc_t *fd = malloc(sizeof(file_desc_t));
    if (fd == NULL) {
        perror("malloc");
        return NULL;
    }
    fd->filename = strdup(filename);
    if (fd->filename == NULL) {
        perror("strdup");
        free(fd);
        return NULL;
    }
    fd->fp = fopen(filename, mode);
    if (fd->fp == NULL) {
        perror("fopen");
        free(fd->filename);
        free(fd);
        return NULL;
    }
    return fd;
}

// A function to close a file
void close_file(file_desc_t *fd) {
    if (fd == NULL) {
        return;
    }
    if (fd->fp != NULL) {
        fclose(fd->fp);
    }
    if (fd->filename != NULL) {
        free(fd->filename);
    }
    free(fd);
}

// A function to read a line from a file
char *read_line(file_desc_t *fd) {
    if (fd == NULL || fd->fp == NULL) {
        return NULL;
    }
    char *line = NULL;
    size_t len = 0;
    ssize_t nread = getline(&line, &len, fd->fp);
    if (nread == -1) {
        perror("getline");
        free(line);
        return NULL;
    }
    return line;
}

// A function to write a line to a file
int write_line(file_desc_t *fd, const char *line) {
    if (fd == NULL || fd->fp == NULL) {
        return -1;
    }
    int nwritten = fputs(line, fd->fp);
    if (nwritten == EOF) {
        perror("fputs");
        return -1;
    }
    return nwritten;
}

// A function to copy the contents of one file to another
int copy_file(file_desc_t *src, file_desc_t *dest) {
    if (src == NULL || src->fp == NULL || dest == NULL || dest->fp == NULL) {
        return -1;
    }
    char *line;
    while ((line = read_line(src)) != NULL) {
        int nwritten = write_line(dest, line);
        free(line);
        if (nwritten == -1) {
            return -1;
        }
    }
    return 0;
}

int main() {
    // Open the input file
    file_desc_t *input_fd = open_file("input.txt", "r");
    if (input_fd == NULL) {
        return EXIT_FAILURE;
    }

    // Open the output file
    file_desc_t *output_fd = open_file("output.txt", "w");
    if (output_fd == NULL) {
        close_file(input_fd);
        return EXIT_FAILURE;
    }

    // Copy the contents of the input file to the output file
    int copy_result = copy_file(input_fd, output_fd);
    if (copy_result == -1) {
        close_file(input_fd);
        close_file(output_fd);
        return EXIT_FAILURE;
    }

    // Close the input file
    close_file(input_fd);

    // Close the output file
    close_file(output_fd);

    return EXIT_SUCCESS;
}