//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FIB 1000000
#define MAX_WIDTH 80

void print_fibonacci(int n) {
    int a = 0, b = 1, c;

    printf("Fibonacci sequence up to %d terms:\n", n);

    for (int i = 0; i < n; i++) {
        printf("%d ", a);
        c = a + b;
        a = b;
        b = c;
    }

    printf("\n");
}

int main() {
    srand(time(NULL));

    int width = rand() % MAX_WIDTH + 20;
    int height = rand() % MAX_FIB + 10;
    int num_terms = height * width;

    printf("Welcome to the Fibonacci Sequence Visualizer!\n");
    printf("Press any key to begin...\n");
    getchar();

    system("clear");

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int term = i * width + j;

            if (term < num_terms) {
                int color = rand() % 7 + 30;
                printf("\033[1;%dm ", color);
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }

    print_fibonacci(num_terms);

    return 0;
}