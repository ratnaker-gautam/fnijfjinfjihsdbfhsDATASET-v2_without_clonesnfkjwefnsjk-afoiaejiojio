//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: energetic
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define WIDTH 50
#define HEIGHT 10
#define DELAY 100000

typedef struct {
    char c;
    int x, y;
} Pattern;

Pattern patterns[] = {
    {'*', 1, 1}, {'#', 1, 2}, {'O', 2, 1}, {'!', 2, 2}, {'%', 3, 1},
    {'@', 3, 2}, {'&', 3, 3}, {'^', 4, 1}, {'$', 4, 2}, {'_', 4, 3},
    {'=', 5, 1}, {'+', 5, 2}, {'-', 5, 3}, {'|', 5, 4}, {'<', 6, 1},
    {'>', 6, 2}, {'(', 6, 3}, {')', 6, 4}, {'[', 6, 5}, {']', 6, 6},
    {'{', 7, 1}, {'}', 7, 2}, {'\\', 7, 3}, {'/', 7, 4}, {'|', 7, 5},
    {'_', 7, 6}, {'|', 7, 7}
};

void print_pattern(Pattern p) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (x + p.x < 0 || x + p.x >= WIDTH || y + p.y < 0 || y + p.y >= HEIGHT)
                continue;
            putchar(p.c);
            fputc((x < WIDTH - 1) ? '\t' : '\n', stdout);
            if (x == WIDTH - 1 && y < HEIGHT - 1)
                putchar('\n');
        }
    }
}

int main(int argc, char **argv) {
    srand(time(NULL));
    int i, j, rand_pattern;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            putchar(' ');
        putchar('\n');
    }

    for (i = 0; i < 5; i++) {
        rand_pattern = rand() % 26;
        print_pattern(patterns[rand_pattern]);
        sleep(DELAY / 1000.0);
    }

    return 0;
}