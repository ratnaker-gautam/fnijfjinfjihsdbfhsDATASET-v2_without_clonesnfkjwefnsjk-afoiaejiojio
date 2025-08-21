//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_FIBONACCI 10000
#define NUM_COLORS 8

enum {
    RED = 31,
    GREEN = 32,
    YELLOW = 33,
    BLUE = 34,
    MAGENTA = 35,
    CYAN = 36,
    WHITE = 37,
    BLACK = 30
};

void init_screen(void);
void draw_fibonacci(int max_fibonacci);
int fibonacci(int n);
int random_color(void);

int main(void) {
    srand(time(NULL));

    init_screen();
    draw_fibonacci(MAX_FIBONACCI);

    return 0;
}

void init_screen(void) {
    system("clear");
    printf("\033[2J");

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("\033[H\033[2J");
        }
    }
}

void draw_fibonacci(int max_fibonacci) {
    int x = (WIDTH - 10) / 2;
    int y = (HEIGHT - 5) / 2;

    for (int i = 0; i < max_fibonacci; ++i) {
        int color = random_color();
        printf("\033[38;5;%dm", color);

        int fib_num = fibonacci(i);
        printf("%d", fib_num);

        printf("\033[0m ");

        if (i % 10 == 9) {
            printf("\n");
        }
    }
}

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }

    return fibonacci(n - 1) + fibonacci(n - 2);
}

int random_color(void) {
    return rand() % NUM_COLORS + 30;
}