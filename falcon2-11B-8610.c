//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("Welcome to the Medieval Scientific Calculator!\n");
    printf("What operation would you like to perform?\n");
    printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Exponentiation\n");
    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        int num1, num2;
        printf("Enter the first number: ");
        scanf("%d", &num1);
        printf("Enter the second number: ");
        scanf("%d", &num2);
        printf("The sum is: %d\n", num1 + num2);
    } else if (choice == 2) {
        int num1, num2;
        printf("Enter the first number: ");
        scanf("%d", &num1);
        printf("Enter the second number: ");
        scanf("%d", &num2);
        printf("The difference is: %d\n", num1 - num2);
    } else if (choice == 3) {
        int num1, num2;
        printf("Enter the first number: ");
        scanf("%d", &num1);
        printf("Enter the second number: ");
        scanf("%d", &num2);
        printf("The product is: %d\n", num1 * num2);
    } else if (choice == 4) {
        int num1, num2;
        printf("Enter the first number: ");
        scanf("%d", &num1);
        printf("Enter the second number: ");
        scanf("%d", &num2);
        printf("The quotient is: %d\n", num1 / num2);
    } else if (choice == 5) {
        int base, exponent;
        printf("Enter the base number: ");
        scanf("%d", &base);
        printf("Enter the exponent: ");
        scanf("%d", &exponent);
        printf("The result is: %d\n", pow(base, exponent));
    } else {
        printf("Invalid choice. Please try again.\n");
    }
    return 0;
}