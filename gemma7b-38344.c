//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int n = 0, m = 0, i = 0, j = 0, x = 0, y = 0, z = 0, r = 0, t = 0;
    char c;

    printf("Welcome to the Crazy Math Party!\n");
    printf("Let's play a wild game!\n");

    // Generate random numbers
    srand(time(NULL));
    n = rand() % 10 + 1;
    m = rand() % 10 + 1;

    // Calculate the factorial of n
    x = 1;
    for (i = 1; i <= n; i++)
    {
        x = x * i;
    }

    // Calculate the exponent of m
    y = 0;
    while (m > 0)
    {
        r = m % 2;
        y = y + r * pow(2, m - 1);
        m = m / 2;
    }

    // Calculate the area of a circle
    z = 22 / 7 * r * r;

    // Print the results
    printf("Here are your results:\n");
    printf("N = %d, Factorial of N = %d\n", n, x);
    printf("M = %d, Exponent of M = %d\n", m, y);
    printf("Area of a Circle = %d\n", z);

    // Play a guessing game
    printf("Now, guess what number I'm thinking of...\n");
    scanf("%c", &c);

    // Check if the guess is correct
    if (c == 'a')
    {
        printf("You guessed it! The number is %d.\n", n);
    }
    else
    {
        printf("Sorry, you didn't guess it. The number is %d.\n", n);
    }

    return 0;
}