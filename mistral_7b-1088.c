//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 10
#define CHARS "!@#$%^&*()_+-={}[]|\\:;\"<>,.?/~`"
#define BUFFER_SIZE 1024

typedef struct {
    int x, y;
} point;

void print_char(char c) {
    write(STDOUT_FILENO, &c, 1);
}

void print_pattern(point start, int len, char *chars) {
    int i;
    point current = start;

    for (i = 0; i < len; i++) {
        print_char(chars[i % strlen(chars)]);
        current.x++;

        if (current.x >= WIDTH) {
            current.x = 0;
            current.y++;

            if (current.y >= HEIGHT)
                break;

            print_char('\n');
        }
    }
}

void generate_random_point(point *point) {
    point->x = rand() % WIDTH;
    point->y = rand() % HEIGHT;
}

void create_file(char *filename) {
    int fd = open(filename, O_CREAT | O_TRUNC | O_RDWR, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

int main() {
    srand(time(NULL));
    point start_point;
    generate_random_point(&start_point);
    int len = rand() % 20 + 10;

    create_file("output.txt");

    printf("\033[2J"); // clear terminal

    print_pattern(start_point, len, CHARS);

    point current;
    generate_random_point(&current);

    FILE *file = fopen("output.txt", "w");

    if (file != NULL) {
        print_pattern(current, len, CHARS);
        fclose(file);

        printf("\nPattern saved to output.txt\n");
    } else {
        perror("Error creating file");
    }

    return EXIT_SUCCESS;
}