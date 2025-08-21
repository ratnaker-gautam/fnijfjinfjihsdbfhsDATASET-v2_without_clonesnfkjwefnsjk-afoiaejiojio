//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 1024
#define HEIGHT 1024
#define BUFFER_SIZE (WIDTH * HEIGHT * sizeof(unsigned int))
#define COLOR_SIZE 3

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

void multiply_matrices(const Color matrices[WIDTH][HEIGHT], const Color a[WIDTH][HEIGHT], Color result[WIDTH][HEIGHT]) {
    int i, j, k;

    for (i = 0; i < WIDTH; ++i) {
        for (j = 0; j < HEIGHT; ++j) {
            result[i][j].r = result[i][j].g = result[i][j].b = 0;
            for (k = 0; k < WIDTH; ++k) {
                result[i][j].r += a[i][k].r * matrices[k][j].r;
                result[i][j].g += a[i][k].g * matrices[k][j].g;
                result[i][j].b += a[i][k].b * matrices[k][j].b;
            }
        }
    }
}

void fill_random_matrix(Color matrices[WIDTH][HEIGHT]) {
    int i, j;

    srand(time(NULL));
    for (i = 0; i < WIDTH; ++i) {
        for (j = 0; j < HEIGHT; ++j) {
            matrices[i][j].r = rand() % 256;
            matrices[i][j].g = rand() % 256;
            matrices[i][j].b = rand() % 256;
        }
    }
}

void print_matrix(const Color matrix[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < WIDTH; ++i) {
        for (j = 0; j < HEIGHT; ++j) {
            printf("(%u, %u) -> R: %u, G: %u, B: %u\n", i, j, matrix[i][j].r, matrix[i][j].g, matrix[i][j].b);
        }
        printf("\n");
    }
}

int main() {
    Color a[WIDTH][HEIGHT], b[WIDTH][HEIGHT], result[WIDTH][HEIGHT];

    fill_random_matrix(a);
    fill_random_matrix(b);

    clock_t start = clock();
    multiply_matrices(b, a, result);
    clock_t end = clock();

    printf("\nFirst Matrix:\n");
    print_matrix(a);

    printf("\nSecond Matrix:\n");
    print_matrix(b);

    printf("\nResult of Multiplication:\n");
    print_matrix(result);

    printf("\nTime taken: %f ms\n", (float)(end - start) / CLOCKS_PER_SEC);

    return 0;
}