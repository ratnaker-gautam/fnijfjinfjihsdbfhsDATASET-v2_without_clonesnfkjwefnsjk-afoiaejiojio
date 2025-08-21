//MISTRAL-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define WIDTH 60
#define HEIGHT 20
#define DELAY 100000

void print_ascii_art(void) {
    printf("\033[1;31m"); // Set color to red
    printf("\n");
    printf("  _______       _______  _______  _______  _______\n");
    printf(" |\\     ___\\     |\\     ___\\|\\     ___\\|\\     ___\\\n");
    printf(" | \\    \\___|     | \\    \\___| \\    \\___| \\    \\___|\n");
    printf(" |  \\_________    |  \\_________|  \\_________|  \\_________\n");
    printf(" |________|__|    |________|__| \\________|__| \\________|\n");
    printf("|\\      \\____|    |\\      \\____|  \\      \\____|  \\      \\_\n");
    printf("| \\      |     |    | \\      |     | \\      |     | \\      |\n");
    printf("|  \\     |     |    |  \\     |     |  \\     |     |  \\     |\n");
    printf("|   \\____|     |____|   \\____|_____|   \\____|_____|   \\____|\n");
    printf("\n");
    printf("\033[0m"); // Reset color
}

void print_fibonacci(int fib, int max) {
    int i;

    if (fib > max)
        return;

    printf("\033[1;34m%d\033[1;33m -> ", fib);
    for (i = 0; i < WIDTH * HEIGHT / 2; ++i)
        putchar(46);
    printf("\n");

    fibonacci(fib - 1, &fib, max);
    fibonacci(fib - 2, &fib, max);
}

void fibonacci(int a, int *b, int max) {
    int c;

    if (*b >= max)
        return;

    c = *b + a;
    print_fibonacci(c, max);

    *b = c;
}

int main(void) {
    int fib;

    print_ascii_art();

    fib = 0;
    fibonacci(2, &fib, WIDTH * HEIGHT / 2);

    usleep(DELAY);

    return 0;
}