//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 6
#define MATRIX_SIZE (SIZE * SIZE)

void init_matrix(int *matrix) {
    for (int i = 0; i < MATRIX_SIZE; ++i)
        matrix[i] = i % 2 == 0 ? i + 1 : -(i + 1);
}

void print_matrix(int *matrix) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j)
            printf("%d%c", matrix[i * SIZE + j], j == SIZE - 1 ? '\n' : ' ');
    }
}

int check_match(int *matrix, int x, int y, int *prev_x, int *prev_y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
        return 0;

    if (matrix[x * SIZE + y] != -(prev_x[0] * SIZE + prev_y[0])) {
        matrix[x * SIZE + y] = 0;
        matrix[prev_x[0] * SIZE + prev_y[0]] = 0;
        return 0;
    }

    prev_x[1] = x;
    prev_y[1] = y;
    return 1;
}

int main() {
    srand(time(NULL));
    int matrix[MATRIX_SIZE], prev_x[2], prev_y[2] = {-1, -1};

    init_matrix(matrix);
    shuffle_matrix(matrix, MATRIX_SIZE);
    print_matrix(matrix);

    int moves = 0;
    while (moves < SIZE * SIZE / 2) {
        int x, y;
        scanf("%d%d", &x, &y);

        if (!check_match(matrix, x, y, prev_x, prev_y)) {
            printf("Try again!\n");
            continue;
        }

        prev_x[0] = x;
        prev_y[0] = y;
        moves++;
    }

    printf("Congratulations! You've won.\n");
    return 0;
}

void shuffle_matrix(int *matrix, int size) {
    for (int i = SIZE; i < size; ++i) {
        int r = rand() % size;
        int temp = matrix[i];
        matrix[i] = matrix[r];
        matrix[r] = temp;
    }
}