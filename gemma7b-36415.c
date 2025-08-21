//Gemma-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Define the Fibonacci sequence function
int fibonacci(int n)
{
    if (n <= 1)
    {
        return n;
    }
    else
    {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Main function
int main()
{
    // Create an array to store the Fibonacci numbers
    int fib_array[100];

    // Calculate the Fibonacci numbers
    for (int i = 0; i < 100; i++)
    {
        fib_array[i] = fibonacci(i);
    }

    // Print the Fibonacci numbers
    for (int i = 0; i < 100; i++)
    {
        printf("%d ", fib_array[i]);
    }

    // Print a newline
    printf("\n");

    // Draw the Fibonacci sequence
    for (int i = 0; i < 100; i++)
    {
        int height = fib_array[i];

        // Draw a bar of height h
        for (int j = 0; j < height; j++)
        {
            printf("%c", '*');
        }

        // Print a newline
        printf("\n");
    }

    return 0;
}