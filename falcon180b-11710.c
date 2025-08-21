//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_NUM 1000
#define MAX_COLOR 7

typedef struct {
    int x;
    int y;
    int color;
} pixel;

void init_pixels(pixel *pixels, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        pixels[i].x = i % width;
        pixels[i].y = i / width;
        pixels[i].color = rand() % MAX_COLOR;
    }
}

void print_pixels(pixel *pixels, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        printf("\033[38;5;%dm  ", pixels[i].color + 1);
    }
}

void generate_fibonacci(int num, int *fibonacci) {
    fibonacci[0] = 0;
    fibonacci[1] = 1;
    for (int i = 2; i < num; i++) {
        fibonacci[i] = fibonacci[i - 1] + fibonacci[i - 2];
    }
}

void draw_fibonacci(pixel *pixels, int width, int height, int *fibonacci, int num) {
    for (int i = 0; i < num; i++) {
        int x = (fibonacci[i] / MAX_NUM) * (WIDTH - 1);
        int y = HEIGHT - 1 - (fibonacci[i] % MAX_NUM) / MAX_NUM * (HEIGHT - 1);
        pixels[y * WIDTH + x].color = rand() % MAX_COLOR;
    }
}

int main() {
    srand(time(NULL));

    pixel pixels[WIDTH * HEIGHT];
    init_pixels(pixels, WIDTH, HEIGHT);

    int fibonacci[MAX_NUM];
    int num = rand() % MAX_NUM + 1;
    generate_fibonacci(num, fibonacci);

    draw_fibonacci(pixels, WIDTH, HEIGHT, fibonacci, num);

    printf("\033[2J");
    print_pixels(pixels, WIDTH, HEIGHT);

    return 0;
}