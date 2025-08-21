//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_FILE_SIZE 1024 * 1024
#define MAX_BUFFER_SIZE 4096

// Function to read a file line by line
void read_file(const char *file_name) {
    int fd = open(file_name, O_RDONLY);
    char buffer[MAX_BUFFER_SIZE];
    char *line = NULL;
    size_t line_size = 0;

    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    while (read(fd, buffer, MAX_BUFFER_SIZE) > 0) {
        line = buffer;
        line_size = strcspn(line, "\n");
        printf("%s", line);
        if (line_size > 0) {
            printf("\n");
        }
    }

    close(fd);
}

// Function to write a file line by line
void write_file(const char *file_name) {
    int fd = open(file_name, O_WRONLY);
    char buffer[MAX_BUFFER_SIZE];
    char *line = NULL;
    size_t line_size = 0;

    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    while (1) {
        printf("Enter a line: ");
        fgets(buffer, MAX_BUFFER_SIZE, stdin);
        line = buffer;
        line_size = strcspn(line, "\n");
        write(fd, line, line_size);
        if (line_size > 0 && line[line_size - 1] == '\n') {
            break;
        }
    }

    close(fd);
}

int main() {
    const char *file_name = "example.txt";

    // Read the file line by line
    read_file(file_name);

    // Write a new file line by line
    write_file(file_name);

    return 0;
}