//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: systematic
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

typedef struct {
    int x, y;
} point;

point get_random_point() {
    point p;
    p.x = rand() % WIDTH;
    p.y = rand() % HEIGHT;
    return p;
}

void print_char(char c, int x, int y) {
    int row = y * WIDTH;
    printf("\033[%d;%dH%c", y + 1, x, c);
    if (x < WIDTH - 1) {
        printf("\033[%d;%dH", y + 1, x + 1);
        putchar(' ');
    }
}

void print_square(int x, int y, char c) {
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0) {
                print_char(c, x + j, y);
            } else {
                print_char(' ', x + j, y);
                if (j < WIDTH - 1) {
                    print_char(' ', x + j + 1, y);
                }
            }
        }
        print_char('\n', x, y + (i == 0 ? 1 : 0));
    }
}

void print_random_char(int x, int y) {
    int i;
    char chars[] = "!@#$%^&*()_+{}|:<>?";
    print_square(x, y, chars[rand() % strlen(chars)]);
}

int main() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            point p = get_random_point();
            print_random_char(p.x, p.y);
        }
    }
    return 0;
}