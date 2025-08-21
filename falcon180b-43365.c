//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

int main()
{
    int num1, num2, result;
    char operation;

    // seed the random number generator
    srand(time(NULL));

    // get two random numbers
    num1 = rand() % 100;
    num2 = rand() % 100;

    // get a random arithmetic operation
    operation = rand() % 4;

    // perform the arithmetic operation
    switch (operation)
    {
        case 0:
            result = num1 + num2;
            printf("Result: %d + %d = %d\n", num1, num2, result);
            break;
        case 1:
            result = num1 - num2;
            printf("Result: %d - %d = %d\n", num1, num2, result);
            break;
        case 2:
            result = num1 * num2;
            printf("Result: %d * %d = %d\n", num1, num2, result);
            break;
        case 3:
            if (num2 == 0)
            {
                printf("Error: Division by zero\n");
            }
            else
            {
                result = num1 / num2;
                printf("Result: %d / %d = %d\n", num1, num2, result);
            }
            break;
    }

    return 0;
}