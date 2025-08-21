//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int main() {
    int choice;
    float num1, num2;
    char operator;

    printf("Welcome to the Post-Apocalyptic Scientific Calculator!\n");
    printf("Please enter your choice:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Exit\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter first number: ");
            scanf("%f", &num1);
            printf("Enter second number: ");
            scanf("%f", &num2);
            printf("%.2f + %.2f = %.2f\n", num1, num2, num1 + num2);
            break;
        case 2:
            printf("Enter first number: ");
            scanf("%f", &num1);
            printf("Enter second number: ");
            scanf("%f", &num2);
            printf("%.2f - %.2f = %.2f\n", num1, num2, num1 - num2);
            break;
        case 3:
            printf("Enter first number: ");
            scanf("%f", &num1);
            printf("Enter second number: ");
            scanf("%f", &num2);
            printf("%.2f * %.2f = %.2f\n", num1, num2, num1 * num2);
            break;
        case 4:
            printf("Enter first number: ");
            scanf("%f", &num1);
            printf("Enter second number: ");
            scanf("%f", &num2);
            if(num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
            } else {
                printf("%.2f / %.2f = %.2f\n", num1, num2, num1 / num2);
            }
            break;
        case 5:
            printf("Enter a number: ");
            scanf("%f", &num1);
            printf("Square root of %.2f = %.2f\n", num1, sqrt(num1));
            break;
        case 6:
            printf("Enter base number: ");
            scanf("%f", &num1);
            printf("Enter power: ");
            scanf("%f", &num2);
            printf("%.2f raised to the power of %.2f = %.2f\n", num1, num2, pow(num1, num2));
            break;
        case 7:
            printf("Exiting calculator...\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
    }

    return 0;
}