//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BUFFER_SIZE 1024

bool is_file_exist(char *path) {
    struct stat info;
    return (stat(path, &info) == 0);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int ch, count = 0;
    bool is_file = is_file_exist(filename);

    if (!is_file) {
        perror("Error opening file");
        return 1;
    }

    int fd = open(filename, O_RDONLY);
    char buffer[BUFFER_SIZE];

    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    while ((ch = read(fd, buffer, BUFFER_SIZE)) > 0) {
        for (int i = 0; i < ch; i++) {
            if (buffer[i] == '\n' || buffer[i] == ' ') {
                count++;
            }
        }
    }

    if (close(fd) < 0) {
        perror("Error closing file");
        return 1;
    }

    printf("Word count in file \"%s\": %d\n", filename, count);

    return 0;
}