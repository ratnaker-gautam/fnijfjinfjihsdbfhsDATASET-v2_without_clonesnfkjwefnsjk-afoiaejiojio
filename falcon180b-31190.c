//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

void draw_fibonacci_spiral(int num_terms, int x_offset, int y_offset) {
    int x = x_offset - 1;
    int y = y_offset - 1;
    int dx = 0;
    int dy = 1;

    for (int i = 0; i < num_terms; i++) {
        printf("*");
        if (i % 2 == 0) {
            dx = 0;
            dy = 1;
        } else {
            dx = 1;
            dy = 0;
        }
        x += dx;
        y += dy;
    }
}

void generate_fibonacci_spiral(int num_terms) {
    int x_offset = (WIDTH - num_terms) / 2;
    int y_offset = (HEIGHT - num_terms) / 2;

    for (int i = 0; i < num_terms; i++) {
        draw_fibonacci_spiral(i + 1, x_offset, y_offset);
        y_offset++;
    }
}

int main() {
    srand(time(NULL));

    int num_terms = rand() % 100 + 1;
    printf("Generating Fibonacci spiral with %d terms...\n", num_terms);

    system("clear");

    generate_fibonacci_spiral(num_terms);

    printf("\nPress any key to exit.");
    getchar();

    return 0;
}