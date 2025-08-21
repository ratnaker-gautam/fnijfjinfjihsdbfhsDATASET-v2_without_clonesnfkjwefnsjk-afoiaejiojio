//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 21
#define HEIGHT 11

void print_spiral(int **matrix, int rows, int cols, int start_row, int start_col, int end_row, int end_col) {
    int current_row = start_row;
    int current_col = start_col;
    int direction = 1; // 1 for right, -1 for left
    int total_elements = (end_row - start_row + 1) * (end_col - start_col + 1);

    if (rows * cols < total_elements) {
        printf("Invalid input: The spiral pattern cannot be printed with the given dimensions.\n");
        exit(EXIT_FAILURE);
    }

    while (total_elements > 0) {
        // Print the current row
        for (int i = current_col; i < end_col && total_elements > 0; ++i) {
            printf("%d ", matrix[current_row][i]);
            ++total_elements;
        }
        ++current_row;

        if (current_row > end_row) {
            break;
        }

        // Print the remaining elements in the current column
        for (int i = current_row; i < end_row && total_elements > 0; --i) {
            printf("%d ", matrix[i][end_col - 1]);
            --total_elements;
        }
        --current_col;

        if (current_col < start_col) {
            break;
        }

        // Print the remaining elements in the current row, except the first one
        for (int i = end_col - 1; i > current_col && total_elements > 0; --i) {
            printf("%d ", matrix[end_row - 1][i]);
            --total_elements;
        }
        --current_row;

        if (current_row < start_row) {
            break;
        }

        // Print the remaining elements in the current column, except the last one
        for (int i = end_row - 1; i > current_row && total_elements > 0; --i) {
            printf("%d ", matrix[i][current_col]);
            --total_elements;
        }
        ++current_col;

        direction *= -1;
    }
}

int main() {
    int rows = HEIGHT;
    int cols = WIDTH;
    int **matrix = malloc(rows * sizeof(int *));

    if (matrix == NULL) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < rows; ++i) {
        matrix[i] = calloc(cols, sizeof(int));

        if (matrix[i] == NULL) {
            printf("Memory allocation failed.\n");
            for (int j = 0; j < i; ++j) {
                free(matrix[j]);
            }
            free(matrix);
            exit(EXIT_FAILURE);
        }

        for (int j = 0; j < cols; ++j) {
            scanf("%d", &matrix[i][j]);
        }
    }

    print_spiral(matrix, rows, cols, 0, 0, rows - 1, cols - 1);

    for (int i = 0; i < rows; ++i) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}