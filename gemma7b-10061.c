//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int n = 5;
    int i, j, k;
    float x, y, z;
    char c;

    // Calculate the factorial of n
    int fact = 1;
    for (i = 1; i <= n; i++)
    {
        fact *= i;
    }

    // Print the factorial of n
    printf("The factorial of %d is %d.\n", n, fact);

    // Calculate the area of a circle
    x = 3.14f;
    y = 5.0f;
    z = x * y * 0.5f * 3.14f;

    // Print the area of the circle
    printf("The area of a circle with radius %f is %f square units.\n", x, z);

    // Find the prime factors of n
    k = 2;
    while (k * k <= n)
    {
        if (n % k == 0)
        {
            printf("%d is a prime factor of %d.\n", k, n);
            n /= k;
        }
        else
        {
            k++;
        }
    }

    // Print the remaining prime factors
    if (n > 1)
    {
        printf("%d is also a prime factor of %d.\n", n, n);
    }

    // Get the user's input
    c = getchar();

    // Return 0
    return 0;
}