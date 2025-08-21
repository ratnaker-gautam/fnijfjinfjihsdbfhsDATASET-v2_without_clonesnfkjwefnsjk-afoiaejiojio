//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: innovative
#include <stdio.h>
#define MAX_ROWS 10

void print_triangle(int row) {
    int i, n;

    if (row < 0) {
        printf("\n");
        return;
    }

    n = row;

    printf("%d ", 1);
    for (i = 1; i <= row - 1; i++) {
        printf("%d ", binomial_coefficient(n, i) / pow(row, i) / pow(row - i, i));
    }

    printf("\n");

    print_triangle(row - 1);
}

int binomial_coefficient(int n, int k) {
    if (k > n) {
        return 0;
    }

    if (k == 0 || n == k || k == n - k) {
        return 1;
    }

    return binomial_coefficient(n - 1, k) + binomial_coefficient(n - 1, k - 1);
}

int main() {
    int rows;

    printf("Enter the number of rows: ");
    scanf("%d", &rows);

    if (rows < 0 || rows > MAX_ROWS) {
        printf("Invalid number of rows.\n");
        return 1;
    }

    print_triangle(rows);

    return 0;
}