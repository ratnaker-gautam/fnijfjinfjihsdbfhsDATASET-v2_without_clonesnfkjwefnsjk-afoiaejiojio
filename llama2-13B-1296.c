//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define MAX_LINE_LENGTH 1024

int main() {
    char *line = NULL;
    size_t line_length = 0;
    size_t buffer_size = 0;
    int fd = 0;
    int ret = 0;

    // Open the file in read-only mode
    fd = open("input.txt", O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Get the file size
    ret = fseek(fd, 0, SEEK_END);
    if (ret == -1) {
        perror("Error seeking to end of file");
        return 1;
    }
    buffer_size = ftell(fd);
    ret = fseek(fd, 0, SEEK_SET);
    if (ret == -1) {
        perror("Error seeking to beginning of file");
        return 1;
    }

    // Allocate memory for the buffer
    line = malloc(buffer_size);
    if (line == NULL) {
        perror("Error allocating memory for buffer");
        return 1;
    }

    // Read the file into the buffer
    ret = read(fd, line, buffer_size);
    if (ret == -1) {
        perror("Error reading file");
        return 1;
    }

    // Find the longest line in the buffer
    char *longest_line = NULL;
    size_t longest_line_length = 0;
    for (size_t i = 0; i < buffer_size; i++) {
        if (line[i] == '\n') {
            size_t line_length = i - line_length;
            if (line_length > longest_line_length) {
                longest_line_length = line_length;
                longest_line = line + line_length;
            }
        }
    }

    // Print the longest line
    printf("%s\n", longest_line);

    // Free the memory allocated for the buffer
    free(line);

    // Close the file
    close(fd);

    return 0;
}