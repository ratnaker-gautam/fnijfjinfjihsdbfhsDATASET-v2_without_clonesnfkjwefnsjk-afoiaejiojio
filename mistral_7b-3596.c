//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 10
#define MAX_CHAR 255
#define FRAMES 10

typedef struct {
    int x, y;
} position;

void print_char(int x, int y, char c) {
    printf("\033[%d;%dH%c", y, x, c);
}

void clear_console(void) {
    printf("\033[2J");
}

void draw_frame(int x, int y, int size) {
    int i;
    char corner = '╔';
    char horizontal = '═';
    char vertical = '╦';
    char diagonal = '╠';
    char end_corner = '╚';
    char end_horizontal = '═';
    char end_vertical = '╣';
    char end_diagonal = '╩';

    print_char(x - size, y, corner);

    for (i = 0; i < size * 2; i++) {
        print_char(x + i, y, horizontal);
    }

    print_char(x + size, y, corner);

    for (i = y + 1; i < y + size; i++) {
        print_char(x, i, vertical);

        for (int j = x + 1; j <= x + size - 1; j++) {
            print_char(j, i, diagonal);
        }

        print_char(x + size, i, vertical);
    }

    print_char(x - size, y + size, end_corner);

    for (i = 0; i < size * 2; i++) {
        print_char(x + i, y + size, end_horizontal);
    }

    print_char(x + size, y + size, end_corner);
}

void print_pattern(void) {
    int i, j;
    position points[FRAMES][4];

    for (i = 0; i < FRAMES; i++) {
        points[i][0].x = (WIDTH / 2) + rand() % (WIDTH / 2);
        points[i][0].y = HEIGHT / 2;

        points[i][1].x = points[i][0].x + rand() % (WIDTH / 4);
        points[i][1].y = points[i][0].y + rand() % (WIDTH / 4);

        points[i][2].x = points[i][0].x - rand() % (WIDTH / 4);
        points[i][2].y = points[i][0].y + rand() % (WIDTH / 4);

        points[i][3].x = points[i][1].x;
        points[i][3].y = points[i][0].y + HEIGHT;

        for (j = 0; j < 4; j++) {
            draw_frame(points[i][j].x, points[i][j].y, 3);
        }

        usleep(100000);
        clear_console();
    }
}

int main(void) {
    srand(time(NULL));

    clear_console();

    print_pattern();

    return 0;
}