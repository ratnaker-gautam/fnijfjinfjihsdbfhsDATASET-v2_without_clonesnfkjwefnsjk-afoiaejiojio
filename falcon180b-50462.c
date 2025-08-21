//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int num1, num2, result;
    int operator;
    char choice;
    int count = 0;

    do
    {
        printf("Enter the number of operations you want to perform: ");
        scanf("%d", &count);
    } while (count <= 0);

    printf("Enter the first number: ");
    scanf("%d", &num1);

    printf("Enter the second number: ");
    scanf("%d", &num2);

    do
    {
        printf("\nEnter the operation you want to perform:\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Modulus\n");
        printf("6. Power\n");
        scanf("%d", &operator);
    } while (operator < 1 || operator > 6);

    switch (operator)
    {
        case 1:
            result = num1 + num2;
            printf("\nResult: %d + %d = %d", num1, num2, result);
            break;
        case 2:
            result = num1 - num2;
            printf("\nResult: %d - %d = %d", num1, num2, result);
            break;
        case 3:
            result = num1 * num2;
            printf("\nResult: %d * %d = %d", num1, num2, result);
            break;
        case 4:
            if (num2 == 0)
            {
                printf("\nError: Division by zero");
            }
            else
            {
                result = num1 / num2;
                printf("\nResult: %d / %d = %d", num1, num2, result);
            }
            break;
        case 5:
            result = num1 % num2;
            printf("\nResult: %d %% %d = %d", num1, num2, result);
            break;
        case 6:
            result = pow(num1, num2);
            printf("\nResult: %d ^ %d = %d", num1, num2, result);
            break;
    }

    return 0;
}