//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void main()
{
    char op;
    int num1, num2, result;
    float fnum1, fnum2, fresult;

    printf("Enter operator (+, -, *, /, %): ");
    op = getchar();

    switch (op)
    {
        case '+':
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 + num2;
            printf("The result is: %d\n", result);
            break;

        case '-':
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 - num2;
            printf("The result is: %d\n", result);
            break;

        case '*':
            printf("Enter two numbers: ");
            scanf("%f %f", &fnum1, &fnum2);
            fresult = fnum1 * fnum2;
            printf("The result is: %.2f\n", fresult);
            break;

        case '/':
            printf("Enter two numbers: ");
            scanf("%f %f", &fnum1, &fnum2);
            fresult = fnum1 / fnum2;
            printf("The result is: %.2f\n", fresult);
            break;

        default:
            printf("Invalid operator.\n");
            break;
    }

    return 0;
}