//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 1000000
#define WIDTH 80
#define HEIGHT 30
#define FONT_SIZE 1
#define CHAR_WIDTH (WIDTH / FONT_SIZE)
#define CHAR_HEIGHT (HEIGHT / FONT_SIZE)
#define NUM_FONT "0123456789"

void draw_char(char c, int x, int y) {
    for (int i = 0; i < FONT_SIZE; i++) {
        for (int j = 0; j < FONT_SIZE; j++) {
            if (NUM_FONT[c - '0'] & (1 << (i * FONT_SIZE + j))) {
                printf("\033[0;31m");
            } else {
                printf("\033[0;0m");
            }
        }
    }
}

void draw_num(int n, int x, int y) {
    int abs_n = abs(n);
    int sign = n < 0? -1 : 1;
    int i = 0;
    while (abs_n > 0) {
        int digit = abs_n % 10;
        draw_char(digit + '0', x + i * CHAR_WIDTH, y);
        abs_n /= 10;
        i++;
    }
    if (n < 0) {
        draw_char('-', x + i * CHAR_WIDTH, y);
    }
}

void draw_fibonacci(int n, int x, int y) {
    int a = 0, b = 1, c;
    for (int i = 0; i < n; i++) {
        draw_num(a, x + i * CHAR_WIDTH, y);
        draw_num(b, x + i * CHAR_WIDTH + (CHAR_WIDTH - 1), y);
        c = a + b;
        a = b;
        b = c;
    }
}

int main() {
    int width, height;
    printf("\033[0;0H");
    printf("\033[2J");
    printf("\033[H");

    srand(time(NULL));
    width = rand() % MAX_VALUE + 1;
    height = rand() % MAX_VALUE + 1;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int n = rand() % 100;
            draw_fibonacci(n, x * CHAR_WIDTH, y * CHAR_HEIGHT);
        }
    }

    return 0;
}