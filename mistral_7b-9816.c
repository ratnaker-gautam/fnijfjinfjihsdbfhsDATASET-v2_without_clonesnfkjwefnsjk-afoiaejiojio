//MISTRAL-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define HEIGHT 25
#define WIDTH 51

typedef struct { int x, y; } point;

void fib(int n, point *arr) {
    if (n <= 0) {
        arr[0] = (point){-1, -1};
        return;
    }

    point a = {0, 0}, b = {0, 1}, c = {0, 0};
    fib(n - 1, &a);
    fib(n - 2, &b);

    c.x = a.x + b.x;
    c.y = a.y + b.y;

    arr[n] = c;
}

void draw(point *arr) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int index = i * WIDTH + j;
            if (index >= 0 && index < 100 && arr[index + 2].y >= 0) {
                printf("\033[%d;%dH%c", i + 1, j + 1, arr[index + 2].x > 0 ? 'O' : ' ');
            } else {
                printf("\033[%d;%dH%c", i + 1, j + 1, '#');
            }
        }
        printf("\033[%d;%dH>\n", i + 1, 1);
    }

    for (int i = 0; i < 100; i++) {
        int x = arr[i].x, y = arr[i].y;
        printf("\033[%d;%dH%d ", i + 1, y + 1, x);
    }

    printf("\033[%d;%dHPress Enter to exit.\n", HEIGHT + 1, 1);
    getchar();
}

int main() {
    srand(time(NULL));

    point arr[WIDTH * HEIGHT + 100];
    fib(10, arr);

    arr[100].x = WIDTH / 2;
    arr[100].y = HEIGHT / 2;

    draw(arr);

    return 0;
}