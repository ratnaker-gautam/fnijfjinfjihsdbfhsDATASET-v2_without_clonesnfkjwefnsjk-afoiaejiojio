//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a function to perform arithmetic operations
void arithmetic_operations(int n, int choice) {
    int sum = 0;
    int product = 1;
    int i;

    switch(choice) {
        case 1: // Addition
            for(i = 1; i <= n; i++) {
                sum += i;
            }
            printf("The sum of first %d natural numbers is: %d\n", n, sum);
            break;
        case 2: // Multiplication
            for(i = 1; i <= n; i++) {
                product *= i;
            }
            printf("The product of first %d natural numbers is: %d\n", n, product);
            break;
        case 3: // Factorial
            int fact = 1;
            for(i = 1; i <= n; i++) {
                fact *= i;
            }
            printf("The factorial of %d is: %d\n", n, fact);
            break;
        case 4: // Power
            int base = 2;
            int exponent = n;
            int result = pow(base, exponent);
            printf("The result of %d raised to the power %d is: %d\n", base, exponent, result);
            break;
        default:
            printf("Invalid choice\n");
            break;
    }
}

int main() {
    int n, choice;

    printf("Enter a number: ");
    scanf("%d", &n);

    printf("Enter your choice of operation:\n");
    printf("1. Addition\n");
    printf("2. Multiplication\n");
    printf("3. Factorial\n");
    printf("4. Power\n");
    scanf("%d", &choice);

    arithmetic_operations(n, choice);

    return 0;
}