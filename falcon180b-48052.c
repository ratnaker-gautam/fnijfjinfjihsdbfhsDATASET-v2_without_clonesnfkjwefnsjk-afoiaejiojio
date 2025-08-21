//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    int num1, num2, operator, result;
    char choice;
    printf("Welcome to the Arithmetic Calculator!\n");
    srand(time(NULL));
    do {
        printf("\nEnter your choice:\n");
        printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square\n6. Cube\n7. Square Root\n8. Power\n9. Exit\n");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("\nEnter two numbers:\n");
                scanf("%d %d", &num1, &num2);
                result = num1 + num2;
                printf("Result: %d\n", result);
                break;
            case 2:
                printf("\nEnter two numbers:\n");
                scanf("%d %d", &num1, &num2);
                result = num1 - num2;
                printf("Result: %d\n", result);
                break;
            case 3:
                printf("\nEnter two numbers:\n");
                scanf("%d %d", &num1, &num2);
                result = num1 * num2;
                printf("Result: %d\n", result);
                break;
            case 4:
                printf("\nEnter two numbers:\n");
                scanf("%d %d", &num1, &num2);
                if(num2 == 0) {
                    printf("Error! Division by zero is not allowed.\n");
                } else {
                    result = num1 / num2;
                    printf("Result: %d\n", result);
                }
                break;
            case 5:
                printf("\nEnter a number:\n");
                scanf("%d", &num1);
                result = num1 * num1;
                printf("Result: %d\n", result);
                break;
            case 6:
                printf("\nEnter a number:\n");
                scanf("%d", &num1);
                result = num1 * num1 * num1;
                printf("Result: %d\n", result);
                break;
            case 7:
                printf("\nEnter a number:\n");
                scanf("%d", &num1);
                if(num1 == 0 || num1 == 1) {
                    printf("Error! Square root of 0 and 1 is not defined.\n");
                } else {
                    result = sqrt(num1);
                    printf("Result: %.2f\n", result);
                }
                break;
            case 8:
                printf("\nEnter base and exponent:\n");
                scanf("%d %d", &num1, &num2);
                result = pow(num1, num2);
                printf("Result: %.2f\n", result);
                break;
            case 9:
                printf("\nExiting...\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice!= 9);
    return 0;
}