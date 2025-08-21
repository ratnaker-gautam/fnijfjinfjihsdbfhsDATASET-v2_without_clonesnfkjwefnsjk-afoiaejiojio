//MISTRAL-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX 50
#define WIDTH 50
#define HEIGHT 2 * MAX

void gotoxy(int x, int y) {
    char buf[32];
    sprintf(buf, "\033[%d;%dH", y, x);
    write(STDOUT_FILENO, buf, strlen(buf));
}

void print_block(int value, int x, int y) {
    int size = value > 0 ? value : -value;

    for (int i = 0; i < size; i++) {
        if (i % 2 == 0)
            putchar('#');
        else
            putchar('%');
    }

    putchar('\n');
}

int fib(int n) {
    if (n <= 1)
        return n;
    return fib(n - 1) + fib(n - 2);
}

int main() {
    srand(time(NULL));
    int fib_num = 0;

    puts("\033[H\033[J"); // Clear the terminal

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            putchar(' ');
        putchar('\n');
    }

    printf("\033[%d;1HFibonacci Sequence:\033[%d;%dH", 2, 1, WIDTH + 1);

    int previous = 0, current = 1;
    while (fib_num <= MAX) {
        int next = previous + current;
        fib_num = next;

        gotoxy(WIDTH / 2 + fib_num, HEIGHT - fib_num);
        print_block(next, WIDTH / 2 + fib_num, HEIGHT - fib_num);

        previous = current;
        current = next;
    }

    printf("\nPress any key to exit...");
    getchar();

    return 0;
}