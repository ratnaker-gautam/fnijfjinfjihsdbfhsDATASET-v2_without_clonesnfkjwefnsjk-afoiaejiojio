//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Variables
    int num1 = 5;
    float num2 = 3.14f;
    char letter = 'A';

    // Operators
    int result1 = num1 + 10;
    float result2 = num2 * num1;
    char result3 = letter - 'a';

    // Comparisons
    if (result1 > 15)
    {
        printf("Result 1 is greater than 15.\n");
    }
    else
    {
        printf("Result 1 is less than or equal to 15.\n");
    }

    // Loops
    for (int i = 0; i < 5; i++)
    {
        printf("Iteration %d: Hello, world!\n", i);
    }

    // Arrays
    int numbers[5] = {1, 2, 3, 4, 5};
    printf("Array elements: ");
    for (int i = 0; i < 5; i++)
    {
        printf("%d ", numbers[i]);
    }

    // Functions
    void myFunction(int x)
    {
        printf("Function: x = %d\n", x);
    }

    myFunction(10);

    // Miscellaneous
    switch (result3)
    {
        case 'a':
            printf("Result 3 is a.\n");
            break;
        case 'b':
            printf("Result 3 is b.\n");
            break;
        default:
            printf("Result 3 is not a or b.\n");
            break;
    }

    return 0;
}