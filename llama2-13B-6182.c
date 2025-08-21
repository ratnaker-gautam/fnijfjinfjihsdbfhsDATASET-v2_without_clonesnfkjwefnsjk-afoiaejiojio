//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 100000
#define MIN_NUMBER -100000

int main() {
    int num1, num2, sum, diff, mult, div;
    char op;

    printf("Welcome to the C Math Exercise Program!\n");

    // Exercise 1: Simple Arithmetic
    printf("Enter two numbers: ");
    scanf("%d%c%d", &num1, &op, &num2);
    if (op == '+') {
        sum = num1 + num2;
    } else if (op == '-') {
        diff = num1 - num2;
    } else if (op == '*') {
        mult = num1 * num2;
    } else if (op == '/') {
        div = num1 / num2;
    }

    // Exercise 2: Modular Arithmetic
    printf("Enter two numbers (mod 10): ");
    scanf("%d%c%d", &num1, &op, &num2);
    if (op == '+') {
        sum = num1 + num2 % 10;
    } else if (op == '-') {
        diff = num1 - num2 % 10;
    } else if (op == '*') {
        mult = num1 * num2 % 10;
    } else if (op == '/') {
        div = num1 / num2 % 10;
    }

    // Exercise 3: Bitwise Operations
    printf("Enter two numbers (bitwise): ");
    scanf("%d%c%d", &num1, &op, &num2);
    if (op == '|') {
        sum = num1 | num2;
    } else if (op == '&') {
        sum = num1 & num2;
    } else if (op == '^') {
        sum = num1 ^ num2;
    } else if (op == '~') {
        sum = num1 ^ ~num2;
    }

    // Exercise 4: Random Numbers
    srand(time(NULL));
    num1 = rand() % MAX_NUMBER + MIN_NUMBER;
    num2 = rand() % MAX_NUMBER + MIN_NUMBER;

    // Exercise 5: Complex Numbers
    num1 = 3 + 4i;
    num2 = 2 - 5i;

    // Exercise 6: Matrix Operations
    int mat[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int result[3][3];
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (op == '+') {
                result[i][j] = mat[i][j] + mat[i][j + 1];
            } else if (op == '-') {
                result[i][j] = mat[i][j] - mat[i][j + 1];
            } else if (op == '*') {
                result[i][j] = mat[i][j] * mat[i][j + 1];
            } else if (op == '/') {
                result[i][j] = mat[i][j] / mat[i][j + 1];
            }
        }
    }

    // Output the results
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    return 0;
}