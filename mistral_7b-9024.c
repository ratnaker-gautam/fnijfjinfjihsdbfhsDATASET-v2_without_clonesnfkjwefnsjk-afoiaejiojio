//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <linux/input.h>

#define WIDTH 80
#define HEIGHT 25
#define DELAY 100000

typedef struct {
    int x, y;
} point;

void gotoxy(int x, int y) {
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    printf("\033[%d;%dH", y, x);
}

void print_border() {
    int i, j;

    for (i = 0; i < HEIGHT + 2; i++) {
        for (j = 0; j < WIDTH + 2; j++) {
            if (i == 0 || i == HEIGHT + 1 || j == 0 || j == WIDTH + 1)
                printf("\033[%d;%d;1m%s\033[0m", i, j, "*");
            else
                printf(" ");
        }
        printf("\n");
    }
}

void print_string(char *str, int x, int y) {
    int len = strlen(str);

    gotoxy(x, y);
    printf("\033[1m%s\033[0m", str);

    for (int i = len; i < WIDTH - len / 2; i++)
        printf(" ");
}

void print_char(char c, int x, int y) {
    gotoxy(x, y);
    printf("\033[1m%c\033[0m", c);
}

void print_point(point p, int x, int y) {
    print_char('O', x, y);
    print_char('O', p.x, p.y);
}

void draw_line(point start, point end, int color) {
    int dx = abs(end.x - start.x), sx = start.x < end.x ? 1 : -1;
    int dy = abs(end.y - start.y), sy = start.y < end.y ? 1 : -1;

    point p = start;

    if (dx > dy) {
        int err = dx / 2;

        while (p.x != end.x || p.y != end.y) {
            print_char(color + '0', p.x, p.y);
            p.x += sx;
            err += dx;

            if (err > dx) {
                p.y += sy;
                err -= dy;
            }
        }
    } else {
        int err = dy / 2;

        while (p.x != end.x || p.y != end.y) {
            print_char(color + '0', p.x, p.y);
            p.y += sy;
            err += dy;

            if (err > dy) {
                p.x += sx;
                err -= dx;
            }
        }
    }
}

point random_point() {
    point p;

    p.x = rand() % WIDTH;
    p.y = rand() % HEIGHT;

    return p;
}

int main() {
    srand(time(NULL));

    int color = 'A';
    point p1, p2;

    print_border();

    while (1) {
        p1 = random_point();
        p2 = random_point();

        draw_line(p1, p2, color);

        print_point(p1, p1.x, p1.y);
        print_point(p2, p2.x, p2.y);

        print_string("Press any key to continue...", WIDTH / 2, HEIGHT);

        getchar();
        system("clear");
    }

    return 0;
}