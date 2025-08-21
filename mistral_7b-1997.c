//MISTRAL-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define WIDTH 51
#define HEIGHT 11
#define DELAY 100000
#define FIB_SIZE 101

typedef struct { int val; char str[3]; } fib_t;

void gotoxy(int x, int y) {
    char buf[32];
    snprintf(buf, sizeof(buf), "\033[%d;%dH", y, x);
    write(STDOUT_FILENO, buf, strlen(buf));
}

void print_fib(fib_t fib[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        gotoxy((WIDTH - strlen(fib[i].str)) / 2, HEIGHT - i);
        printf("%s%s", fib[i].str, i == n - 1 ? "\n" : "");
    }
}

void fib_sequence(fib_t fib[]) {
    fib[0].val = 0; fib[0].str[0] = '0'; fib[0].str[1] = '\0';
    fib[1].val = 1; fib[1].str[0] = '1'; fib[1].str[1] = '\0';

    for (int i = 2; i < FIB_SIZE; i++) {
        fib[i].val = fib[i - 1].val + fib[i - 2].val;
        int len = strlen(fib[i - 1].str) + strlen(fib[i - 2].str) + 1;
        fib[i].str[0] = ' ';
        fib[i].str[1] = '\0';
        fib[i].str[len] = '\0';
        strncat(fib[i].str, fib[i - 1].str, strlen(fib[i - 1].str) + 1);
        strncat(fib[i].str, fib[i - 2].str, strlen(fib[i - 2].str) + 1);
    }
}

int main() {
    fib_t fib[FIB_SIZE];
    fib_sequence(fib);
    printf("\033[2J"); // clear the screen
    print_fib(fib, FIB_SIZE);
    usleep(DELAY);
    return 0;
}