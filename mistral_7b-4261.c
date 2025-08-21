//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define WIDTH 64
#define HEIGHT 64
#define SIZE (WIDTH * HEIGHT)
#define OFFSET 3

static unsigned char pattern[SIZE];

void sierpinski(int x, int y, int side_length) {
    int new_side_length = side_length / 2;

    if (side_length <= 1) return;

    int new_x1 = x + side_length / 2;
    int new_x2 = x + side_length;
    int new_y1 = y + side_length / 2;
    int new_y2 = y + side_length;

    // Recursively call for the new squares
    sierpinski(new_x1, new_y1, new_side_length);
    sierpinski(new_x2, new_y1, new_side_length);
    sierpinski(new_x1, new_y2, new_side_length);
    sierpinski(new_x2, new_y2, new_side_length);

    // Fill the current square with the inverse pattern
    for (int i = y * WIDTH + x; i < y * WIDTH + x + side_length * side_length; ++i) {
        pattern[i] = (pattern[i] == OFFSET) ? 0 : OFFSET;
    }
}

int main() {
    // Initialize the pattern as a solid square
    for (int i = 0; i < SIZE; ++i) pattern[i] = OFFSET;

    // Print the Sierpinski triangle
    sierpinski(0, 0, WIDTH);

    // Create a new file for output
    int fd = open("output.ppm", O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Write the PPM header
    fprintf(fd, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Write the pixel data
    for (int i = 0; i < SIZE; ++i) {
        fprintf(fd, "%d %d %d\n", pattern[i], pattern[i], pattern[i]);
    }

    close(fd);

    return EXIT_SUCCESS;
}