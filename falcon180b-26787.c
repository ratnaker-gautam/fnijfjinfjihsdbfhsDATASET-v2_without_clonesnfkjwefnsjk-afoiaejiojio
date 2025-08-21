//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_FIB 1000

int fibonacci[MAX_FIB];

void init_fibonacci() {
    int i;
    for (i = 0; i < MAX_FIB; i++) {
        fibonacci[i] = 0;
    }
    fibonacci[0] = 1;
    fibonacci[1] = 1;
}

void print_fibonacci(int start, int end) {
    int i;
    for (i = start; i <= end; i++) {
        printf("%d ", fibonacci[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_fibonacci();

    int start = rand() % MAX_FIB;
    int end = rand() % MAX_FIB;

    while (1) {
        system("clear");
        print_fibonacci(start, end);
        start--;
        end++;

        if (start < 0) {
            start = MAX_FIB - 1;
        }
        if (end >= MAX_FIB) {
            end = 0;
        }

        usleep(100000);
    }

    return 0;
}