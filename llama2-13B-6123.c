//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: accurate
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM 100000
#define MIN_NUM -100000

int main() {
    int num1, num2, sum, diff, mult, div;
    char op;
    double result;

    printf("Welcome to the C Math Exercise!\n");

    // Exercise 1: Addition
    printf("Enter two integers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 + num2;
    printf("The sum of %d and %d is %d.\n", num1, num2, sum);

    // Exercise 2: Subtraction
    printf("Enter two integers: ");
    scanf("%d%d", &num1, &num2);
    diff = num1 - num2;
    printf("The difference of %d and %d is %d.\n", num1, num2, diff);

    // Exercise 3: Multiplication
    printf("Enter two integers: ");
    scanf("%d%d", &num1, &num2);
    mult = num1 * num2;
    printf("The product of %d and %d is %d.\n", num1, num2, mult);

    // Exercise 4: Division
    printf("Enter two integers: ");
    scanf("%d%d", &num1, &num2);
    div = num1 / num2;
    if (num2 == 0) {
        printf("Error: division by zero!\n");
    } else {
        printf("The quotient of %d and %d is %d.\n", num1, num2, div);
    }

    // Exercise 5: Modulus
    printf("Enter two integers: ");
    scanf("%d%d", &num1, &num2);
    result = fmod(num1, num2);
    printf("The modulus of %d and %d is %f.\n", num1, num2, result);

    // Exercise 6: Power
    printf("Enter two integers: ");
    scanf("%d%d", &num1, &num2);
    result = pow(num1, num2);
    printf("The power of %d to the power of %d is %f.\n", num1, num2, result);

    // Exercise 7: Random Number
    srand(time(NULL));
    num1 = rand() % MAX_NUM + MIN_NUM;
    num2 = rand() % MAX_NUM + MIN_NUM;
    printf("Random numbers: %d and %d.\n", num1, num2);

    return 0;
}