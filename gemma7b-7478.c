//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX 118

int main()
{
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;

    system("clear");

    printf("Welcome to the Optimized C Periodic Table Quiz!\n");

    printf("-------------------------------------------------------------------\n");
    printf("Group\t\tElement\t\tSymbol\t\tAtomic Number\t\tDensity\n");
    printf("-------------------------------------------------------------------\n");

    for (i = 1; i <= MAX; i++)
    {
        printf("%d\t\t", i);
        switch (i)
        {
            case 1:
                printf("Hydrogen\t\tH\t\t1\t\t0.08\n");
                break;
            case 2:
                printf("Helium\t\tHe\t\t2\t\t0.12\n");
                break;
            case 3:
                printf("Lithium\t\tLi\t\t3\t\t0.53\n");
                break;
            case 4:
                printf("Sodium\t\tNa\t\t4\t\t0.97\n");
                break;
            case 5:
                printf("Potassium\t\tK\t\t5\t\t0.99\n");
                break;
            case 6:
                printf("Calcium\t\tCa\t\t20\t\t1.55\n");
                break;
            default:
                printf("Unknown\t\t\t\t\t\n");
                break;
        }
    }

    printf("-------------------------------------------------------------------\n");
    printf("Thank you for visiting the Optimized C Periodic Table Quiz!\n");

    return 0;
}