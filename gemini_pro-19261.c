//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    // Welcome to my mathematical wonderland, intrepid explorer!

    // Let's embark on a harmonious journey of numbers, shapes, and algorithms.

    // First, a playful dance with integers:

    int a = 7;
    int b = 11;
    printf("Behold, the enchanting waltz of %d and %d!\n", a, b);

    // Time for some arithmetic acrobatics:

    int sum = a + b;
    int difference = a - b;
    int product = a * b;
    int quotient = a / b;
    printf("Prepare for the arithmetic symphony! Sum: %d, Difference: %d, Product: %d, Quotient: %d\n", sum, difference, product, quotient);

    // Now, a voyage into the realm of powers:

    double base = 2.5;
    double exponent = 3.2;
    double power = pow(base, exponent);
    printf("Witness the dance of powers! %.2f raised to the power of %.2f equals %.4f\n", base, exponent, power);

    // Let's explore the trigonometric tango:

    double angleDegrees = 30;
    double angleRadians = angleDegrees * (M_PI / 180);
    double sine = sin(angleRadians);
    double cosine = cos(angleRadians);
    double tangent = tan(angleRadians);
    printf("Behold the trigonometric trio! Sine of %.2f degrees: %.4f, Cosine: %.4f, Tangent: %.4f\n", angleDegrees, sine, cosine, tangent);

    // Time for an algebraic adventure with polynomials:

    int x = 3;
    int y = -2;
    int polynomial = 2 * x * x + 3 * x - 1;
    printf("Unveil the secrets of polynomials! Evaluate 2x^2 + 3x - 1 at x = %d: %d\n", x, polynomial);

    // Embark on a statistical escapade:

    int data[] = {1, 3, 5, 7, 9};
    int dataSize = sizeof(data) / sizeof(int);

    double mean = 0;
    for (int i = 0; i < dataSize; i++)
    {
        mean += data[i];
    }
    mean /= dataSize;
    printf("Witness the statistical sorcery! Mean of the data set: %.2f\n", mean);

    // Finally, a graphical masterpiece:

    int gridSize = 10;
    int graphData[gridSize][gridSize];

    for (int i = 0; i < gridSize; i++)
    {
        for (int j = 0; j < gridSize; j++)
        {
            graphData[i][j] = (i - 5) * (i - 5) + (j - 5) * (j - 5);
        }
    }

    printf("Prepare for the graphical delight!\n");
    for (int i = 0; i < gridSize; i++)
    {
        for (int j = 0; j < gridSize; j++)
        {
            printf("%4d", graphData[i][j]);
        }
        printf("\n");
    }

    // Our mathematical tapestry is complete, intrepid explorer!
    printf("May your adventures in the realm of numbers continue to inspire and captivate!");

    return 0;
}