//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_TERMS 1000000

int main()
{
    int num_terms = 0;
    int max_terms = MAX_TERMS;
    double term1 = 0.0;
    double term2 = 1.0;
    double next_term = 0.0;

    printf("Welcome to the Fibonacci Sequence Visualizer!\n\n");
    printf("This program will generate a visual representation of the Fibonacci sequence\n");
    printf("using a mathematical spiral pattern.\n\n");

    srand(time(NULL));

    while (num_terms < max_terms)
    {
        printf("Press Enter to generate the next Fibonacci number...\n");
        scanf("%*c");

        next_term = term1 + term2;
        term1 = term2;
        term2 = next_term;

        num_terms++;

        if (num_terms == 1)
        {
            printf("Fibonacci number 1: 1\n");
        }
        else if (num_terms == 2)
        {
            printf("Fibonacci number 2: 1\n");
        }
        else
        {
            printf("Fibonacci number %d: %.0f\n", num_terms, term1);
        }

        printf("\n");
    }

    return 0;
}