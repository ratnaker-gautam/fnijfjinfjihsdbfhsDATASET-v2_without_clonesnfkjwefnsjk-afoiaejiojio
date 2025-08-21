//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_CATS 10
#define MAX_MATRICES 3

void print_matrix(int matrix[MAX_CATS][MAX_CATS], int rows, int cols);
void add_matrices(int a[MAX_CATS][MAX_CATS], int b[MAX_CATS][MAX_CATS], int result[MAX_CATS][MAX_CATS], int rows, int cols);
void multiply_matrices(int a[MAX_CATS][MAX_CATS], int b[MAX_CATS][MAX_CATS], int result[MAX_CATS][MAX_CATS], int rows_a, int cols_a, int cols_b);
void generate_order_matrix(int matrix[MAX_CATS][MAX_CATS], int rows, int cols);
void generate_yoga_matrix(int matrix[MAX_CATS][MAX_CATS], int rows, int cols);

int main() {
    int cafe_orders[MAX_CATS][MAX_CATS];
    int yoga_sessions[MAX_CATS][MAX_CATS];
    int total_sessions[MAX_CATS][MAX_CATS];
    int rows = 3, cols = 3;

    printf("Welcome to Catnip Cafe!\n");
    printf("Let's manage our kitty orders and yoga sessions!\n");

    generate_order_matrix(cafe_orders, rows, cols);
    generate_yoga_matrix(yoga_sessions, rows, cols);

    printf("\nHere are the kitty orders:\n");
    print_matrix(cafe_orders, rows, cols);

    printf("\nAnd here are the yoga sessions:\n");
    print_matrix(yoga_sessions, rows, cols);

    add_matrices(cafe_orders, yoga_sessions, total_sessions, rows, cols);
    printf("\nTotal sessions after adding orders and yoga sessions:\n");
    print_matrix(total_sessions, rows, cols);

    printf("\nLet's see what happens when we multiply order and yoga matrices:\n");
    int multiplied_result[MAX_CATS][MAX_CATS];
    multiply_matrices(cafe_orders, yoga_sessions, multiplied_result, rows, cols, cols);
    print_matrix(multiplied_result, rows, cols);

    printf("\nWe have successfully managed our cat cafe matrices!\n");
    return 0;
}

void print_matrix(int matrix[MAX_CATS][MAX_CATS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void add_matrices(int a[MAX_CATS][MAX_CATS], int b[MAX_CATS][MAX_CATS], int result[MAX_CATS][MAX_CATS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
    printf("Catnip powers activated for addition!\n");
}

void multiply_matrices(int a[MAX_CATS][MAX_CATS], int b[MAX_CATS][MAX_CATS], int result[MAX_CATS][MAX_CATS], int rows_a, int cols_a, int cols_b) {
    for (int i = 0; i < rows_a; i++) {
        for (int j = 0; j < cols_b; j++) {
            result[i][j] = 0;
            for (int k = 0; k < cols_a; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    printf("Matrix multiplication: Cat purrs, math occurs!\n");
}

void generate_order_matrix(int matrix[MAX_CATS][MAX_CATS], int rows, int cols) {
    printf("Generating kitty orders ...\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10; // Random orders (0-9 catnip treats)
        }
    }
}

void generate_yoga_matrix(int matrix[MAX_CATS][MAX_CATS], int rows, int cols) {
    printf("Generating kitty yoga sessions ...\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 5; // Random sessions (0-4)
        }
    }
}