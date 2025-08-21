//Gemma-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate nth Fibonacci number
int fibonacci(int n)
{
    if (n <= 1)
        return n;
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}

// Function to draw Fibonacci spiral
void drawFibonacci(int n)
{
    int i, j, x, y, r, d;
    r = n;
    d = 1;
    x = y = 0;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (fibonacci(x) == y)
            {
                printf("o ");
            }
            else
            {
                printf(". ");
            }
        }

        x++;
        y = fibonacci(x);
        printf("\n");
    }

    printf("\n");
}

int main()
{
    drawFibonacci(10);
    drawFibonacci(20);
    drawFibonacci(30);

    return 0;
}