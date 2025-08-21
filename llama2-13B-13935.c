//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100
#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum;
    char op;

    srand(time(NULL));

    printf("Welcome to the Protected Math Lab!\n");

    // Exercise 1: Evaluate the expression (3 + 5) * 2
    num1 = 3 + 5;
    op = '*';
    sum = num1 * 2;
    printf("The result of (3 + 5) * 2 is: %d\n", sum);

    // Exercise 2: Evaluate the expression 10 / (2 - 1)
    num2 = 10;
    op = '/';
    sum = num2 / (2 - 1);
    printf("The result of 10 / (2 - 1) is: %d\n", sum);

    // Exercise 3: Evaluate the expression 4 * (6 - 3)
    num1 = 4;
    op = '*';
    sum = num1 * (6 - 3);
    printf("The result of 4 * (6 - 3) is: %d\n", sum);

    // Exercise 4: Evaluate the expression (8 + 2) / 2
    num2 = 8 + 2;
    op = '/';
    sum = num2 / 2;
    printf("The result of (8 + 2) / 2 is: %d\n", sum);

    // Exercise 5: Evaluate the expression 15 - (7 - 3)
    num1 = 15;
    op = '-';
    sum = num1 - (7 - 3);
    printf("The result of 15 - (7 - 3) is: %d\n", sum);

    // Exercise 6: Evaluate the expression (4 * 6) + 2
    num2 = 4 * 6;
    op = '+';
    sum = num2 + 2;
    printf("The result of (4 * 6) + 2 is: %d\n", sum);

    // Exercise 7: Evaluate the expression 2 * (8 - 4)
    num1 = 2;
    op = '*';
    sum = num1 * (8 - 4);
    printf("The result of 2 * (8 - 4) is: %d\n", sum);

    // Exercise 8: Evaluate the expression (12 + 5) / 3
    num2 = 12 + 5;
    op = '/';
    sum = num2 / 3;
    printf("The result of (12 + 5) / 3 is: %d\n", sum);

    // Exercise 9: Evaluate the expression 10 + (2 * 3)
    num1 = 10;
    op = '+';
    sum = num1 + (2 * 3);
    printf("The result of 10 + (2 * 3) is: %d\n", sum);

    // Exercise 10: Evaluate the expression (4 * 7) + 1
    num2 = 4 * 7;
    op = '+';
    sum = num2 + 1;
    printf("The result of (4 * 7) + 1 is: %d\n", sum);

    return 0;
}