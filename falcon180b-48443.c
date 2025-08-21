//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: genious
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int i, n, choice, flag = 0;
    char str[100];

    printf("Enter a number: ");
    scanf("%d", &n);

    printf("\nEnter your choice:\n");
    printf("1. Square\n");
    printf("2. Cube\n");
    printf("3. Square root\n");
    printf("4. Cube root\n");
    printf("5. Absolute value\n");
    printf("6. Factorial\n");
    printf("7. Power\n");
    printf("8. Logarithm\n");
    printf("9. Trigonometric functions\n");
    printf("10. Random number generator\n");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            printf("Square of %d = %d\n", n, n*n);
            break;

        case 2:
            printf("Cube of %d = %d\n", n, n*n*n);
            break;

        case 3:
            printf("Square root of %d = %.2f\n", n, sqrt(n));
            break;

        case 4:
            printf("Cube root of %d = %.2f\n", n, cbrt(n));
            break;

        case 5:
            printf("Absolute value of %d = %d\n", n, abs(n));
            break;

        case 6:
            printf("Factorial of %d = %d\n", n, tgamma(n+1));
            break;

        case 7:
            printf("Enter the base: ");
            scanf("%d", &n);
            printf("Enter the power: ");
            scanf("%d", &n);
            printf("%.2f raised to the power %.2f = %.2f\n", n, n, pow(n, n));
            break;

        case 8:
            printf("Enter the number: ");
            scanf("%d", &n);
            printf("Logarithm of %d with base 10 = %.2f\n", n, log10(n));
            break;

        case 9:
            printf("Enter the number: ");
            scanf("%d", &n);
            printf("Sine of %.2f = %.2f\n", n, sin(n));
            printf("Cosine of %.2f = %.2f\n", n, cos(n));
            printf("Tangent of %.2f = %.2f\n", n, tan(n));
            break;

        case 10:
            srand(time(0));
            printf("Random number between 1 and 100: %d\n", rand()%100+1);
            break;

        default:
            printf("Invalid choice\n");
    }

    return 0;
}