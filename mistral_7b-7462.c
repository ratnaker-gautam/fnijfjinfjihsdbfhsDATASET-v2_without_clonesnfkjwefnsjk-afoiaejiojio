//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 10
#define CHARS_NUM 50

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int brightness;
} CharInfo;

CharInfo chars[CHARS_NUM] = {
    {'@', 150}, {'#', 140}, {'$', 130}, {'%', 120}, {'&', 110}, {'*', 100},
    {'+', 90}, {'-', 80}, {'.', 70}, {'!', 60}, {'?', 50}, {'(', 40}, {')', 30},
    {':', 20}, {';', 10}, {'_', 5}, {'=', 3}, {'>', 2}, {'<', 1}, {'|', 0}
};

void generate_random_point(Point *point) {
    point->x = rand() % WIDTH;
    point->y = rand() % HEIGHT;
}

void print_char(int x, int y, char symbol) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return;

    printf("\033[%d;%dH%c", y + 1, x + 1, symbol);
}

void print_random_char(int x, int y) {
    Point p;
    generate_random_point(&p);

    int index = rand() % CHARS_NUM;
    CharInfo *c = &chars[index];

    int brightness_diff = abs(c->brightness - 100);
    int distance = sqrt(pow(p.x - x, 2) + pow(p.y - y, 2));

    if (distance < brightness_diff) {
        print_char(x, y, c->symbol);
    }
}

void generate_ascii_art() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            print_random_char(x, y);
        }
        printf("\n");
    }
}

int main() {
    generate_ascii_art();
    return 0;
}