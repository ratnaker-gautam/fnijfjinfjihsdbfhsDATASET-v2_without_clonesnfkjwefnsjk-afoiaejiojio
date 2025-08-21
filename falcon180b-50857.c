//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <limits.h>

int main()
{
    int x = 0, y = 0;
    char op;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate a random operator
    op = rand() % 4;

    // Generate random operands
    switch(op)
    {
        case 0: // Addition
            x = rand() % 100;
            y = rand() % 100;
            break;
        case 1: // Subtraction
            x = rand() % 100;
            y = rand() % 100;
            break;
        case 2: // Multiplication
            x = rand() % 100;
            y = rand() % 100;
            break;
        case 3: // Division
            x = rand() % 100;
            y = rand() % 100;
            break;
    }

    // Display the equation
    printf("Our love is like %d %c %d = ", x, op, y);

    // Calculate the result
    switch(op)
    {
        case 0: // Addition
            printf("%d\n", x + y);
            break;
        case 1: // Subtraction
            printf("%d\n", x - y);
            break;
        case 2: // Multiplication
            printf("%d\n", x * y);
            break;
        case 3: // Division
            if(y == 0)
            {
                printf("Undefined\n");
            }
            else
            {
                printf("%d\n", x / y);
            }
            break;
    }

    return 0;
}