//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>

int main() {
    // function to perform addition
    int add(int a, int b) {
        return a + b;
    }

    // function to perform subtraction
    int sub(int a, int b) {
        return a - b;
    }

    // function to perform multiplication
    int mul(int a, int b) {
        return a * b;
    }

    // function to perform division
    int div(int a, int b) {
        return a / b;
    }

    // function to perform modulo
    int mod(int a, int b) {
        return a % b;
    }

    printf("Welcome to the Scientific Calculator!\n");

    while (1) {
        printf("Enter an operation (+, -, *, /, %, or exit): ");
        char op[100];
        scanf("%s", op);

        if (strcmp(op, "exit") == 0) {
            break;
        } else {
            int num1, num2;
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);

            if (strcmp(op, "+") == 0) {
                printf("The sum of %d and %d is %d\n", num1, num2, add(num1, num2));
            } else if (strcmp(op, "-") == 0) {
                printf("The difference of %d and %d is %d\n", num1, num2, sub(num1, num2));
            } else if (strcmp(op, "*") == 0) {
                printf("The product of %d and %d is %d\n", num1, num2, mul(num1, num2));
            } else if (strcmp(op, "/") == 0) {
                printf("The quotient of %d and %d is %d\n", num1, num2, div(num1, num2));
            } else if (strcmp(op, "%") == 0) {
                printf("The remainder of %d divided by %d is %d\n", num1, num2, mod(num1, num2));
            } else {
                printf("Invalid operation\n");
            }
        }
    }

    return 0;
}