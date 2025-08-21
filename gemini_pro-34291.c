//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
    char c;
} point;

point* points;
int num_points;

void init_points() {
    points = malloc(sizeof(point) * WIDTH * HEIGHT);
    num_points = 0;
}

void add_point(int x, int y, char c) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        points[num_points].x = x;
        points[num_points].y = y;
        points[num_points].c = c;
        num_points++;
    }
}

void draw_points() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char c = ' ';
            for (int i = 0; i < num_points; i++) {
                if (points[i].x == x && points[i].y == y) {
                    c = points[i].c;
                    break;
                }
            }
            printf("%c", c);
        }
        printf("\n");
    }
}

int main() {
    init_points();

    add_point(0, 0, '╔');
    add_point(WIDTH - 1, 0, '╗');
    add_point(0, HEIGHT - 1, '╚');
    add_point(WIDTH - 1, HEIGHT - 1, '╝');
    for (int i = 1; i < WIDTH - 1; i++) {
        add_point(i, 0, '═');
        add_point(i, HEIGHT - 1, '═');
    }
    for (int i = 1; i < HEIGHT - 1; i++) {
        add_point(0, i, '║');
        add_point(WIDTH - 1, i, '║');
    }

    draw_points();

    return 0;
}