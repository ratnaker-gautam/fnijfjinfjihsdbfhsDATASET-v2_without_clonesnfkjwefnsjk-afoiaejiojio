//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define WIDTH 41
#define HEIGHT 6

typedef struct {
    int x, y;
} point;

void print_asterisks(int num) {
    for (int i = 0; i < num; i++) {
        printf("*");
    }
}

void print_spaces(int num) {
    for (int i = 0; i < num; i++) {
        printf(" ");
    }
}

void print_line(point p1, point p2, char symbol) {
    int dx = abs(p2.x - p1.x);
    int sx = p1.x < p2.x ? 1 : -1;
    int dy = abs(p2.y - p1.y);
    int sy = p1.y < p2.y ? 1 : -1;

    point current = p1;

    if (symbol == '\\') {
        int temp = dx;
        dx = dy;
        dy = temp;
        sx = sy;
        sy = -sy;
    }

    while ((current.x != p2.x || current.y != p2.y) && (current.x >= 0 && current.x < WIDTH && current.y >= 0 && current.y < HEIGHT)) {
        printf("%c", symbol);
        current.x += sx;
        current.y += sy;
    }

    printf("\n");
}

int main() {
    point start = {1, 1};
    point end1 = {WIDTH - 2, HEIGHT - 1};
    point end2 = {WIDTH - 2, 0};

    print_line(start, end1, '/');
    print_line(start, end2, '\\');

    for (int i = 0; i < HEIGHT - 2; i++) {
        print_asterisks(WIDTH - 2);
        printf("\n");
    }

    print_asterisks(WIDTH - 2);
    printf("\n");

    point mirror = {WIDTH - 1, HEIGHT - 1};
    print_line(end1, mirror, ' ');
    print_line(end2, mirror, ' ');

    return 0;
}