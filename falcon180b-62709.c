//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main()
{
    // Initialize random seed
    srand(time(NULL));

    // Define number of problems and difficulty level
    int num_problems = 10;
    int difficulty = 3;

    // Define functions for generating problems
    void generate_addition_problem(int a, int b)
    {
        printf("Solve the following addition problem:\n");
        printf("%d + %d = ", a, b);
        scanf("%d", &a);
        if (a == b + a)
        {
            printf("Correct!\n");
        }
        else
        {
            printf("Incorrect.\n");
        }
    }

    void generate_subtraction_problem(int a, int b)
    {
        printf("Solve the following subtraction problem:\n");
        printf("%d - %d = ", a, b);
        scanf("%d", &a);
        if (a == a - b)
        {
            printf("Correct!\n");
        }
        else
        {
            printf("Incorrect.\n");
        }
    }

    void generate_multiplication_problem(int a, int b)
    {
        printf("Solve the following multiplication problem:\n");
        printf("%d x %d = ", a, b);
        scanf("%d", &a);
        if (a == a * b)
        {
            printf("Correct!\n");
        }
        else
        {
            printf("Incorrect.\n");
        }
    }

    void generate_division_problem(int a, int b)
    {
        printf("Solve the following division problem:\n");
        printf("%d / %d = ", a, b);
        scanf("%d", &a);
        if (a == a / b)
        {
            printf("Correct!\n");
        }
        else
        {
            printf("Incorrect.\n");
        }
    }

    // Generate problems based on difficulty level
    switch (difficulty)
    {
        case 1:
            for (int i = 0; i < num_problems; i++)
            {
                generate_addition_problem(rand() % 10, rand() % 10);
            }
            break;
        case 2:
            for (int i = 0; i < num_problems; i++)
            {
                generate_subtraction_problem(rand() % 50, rand() % 50);
            }
            break;
        case 3:
            for (int i = 0; i < num_problems; i++)
            {
                generate_multiplication_problem(rand() % 100, rand() % 10);
            }
            break;
        case 4:
            for (int i = 0; i < num_problems; i++)
            {
                generate_division_problem(rand() % 100, rand() % 10);
            }
            break;
        default:
            printf("Invalid difficulty level.\n");
            return 1;
    }

    return 0;
}