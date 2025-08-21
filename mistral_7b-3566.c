//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define WIDTH 21
#define HEIGHT 11
#define PATTERN_FILE "pattern.txt"

typedef struct {
    int x, y;
} point;

void print_pattern(point *start, char pattern[WIDTH][HEIGHT], int depth) {
    int i, j;
    point curr = *start;

    if (depth > HEIGHT)
        return;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(pattern[j][i]);
            if (j == curr.x && i == curr.y) {
                point next = {j + 1, i};
                if (j < WIDTH - 1 && i >= 0)
                    print_pattern(&next, pattern, depth + 1);
                point next2 = {j + 1, i + 1};
                if (j < WIDTH - 1 && i < HEIGHT - 1)
                    print_pattern(&next2, pattern, depth + 1);
            }
        }
        putchar('\n');
    }
}

int main() {
    int fd;
    char pattern[WIDTH][HEIGHT];

    fd = open(PATTERN_FILE, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    ssize_t bytes_read = read(fd, pattern[0], sizeof(pattern[0][0]) * WIDTH * HEIGHT);
    if (bytes_read != sizeof(pattern[0][0]) * WIDTH * HEIGHT) {
        perror("Error reading file");
        close(fd);
        return 1;
    }

    close(fd);

    point start = {0, 0};
    print_pattern(&start, pattern, 0);

    return 0;
}