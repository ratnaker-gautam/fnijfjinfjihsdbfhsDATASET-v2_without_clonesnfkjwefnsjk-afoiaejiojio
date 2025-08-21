//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define WIDTH 50
#define HEIGHT 10
#define FILENAME "pattern.txt"

void print_pattern(int row) {
    int col;
    for (col = 0; col < WIDTH; col++) {
        if (col % 2 == 0) {
            putchar('*');
        } else {
            putchar(' ');
        }
    }
    putchar('\n');

    if (row < HEIGHT - 1) {
        for (col = 0; col < WIDTH - 2; col++) {
            if (col % 2 == 0) {
                putchar(' ');
            } else {
                putchar('*');
            }
        }
        putchar('|\n');
    }
}

int main() {
    int fd;
    if ((fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)) < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    int row;
    for (row = 0; row < HEIGHT; row++) {
        print_pattern(row);
        if (row < HEIGHT - 1) {
            write(fd, "\n", 1);
        }
    }

    close(fd);

    fd = open(FILENAME, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[WIDTH];
    while (read(fd, buffer, WIDTH) > 0) {
        fwrite(buffer, sizeof(char), WIDTH, stdout);
    }

    close(fd);

    return EXIT_SUCCESS;
}