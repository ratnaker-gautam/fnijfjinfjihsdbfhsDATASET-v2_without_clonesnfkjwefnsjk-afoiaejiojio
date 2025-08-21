//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: scientific
#include <stdio.h>
#include <math.h>

// Define constants and variables
const double PI = 3.14159;
const double EULER_NUMBER = 0.5772156649;
const double SQRT2 = 1.4142135623;
double x, y, z, w;

// Function to calculate the Euler-Mascheroni constant
double eulermascheroni(void)
{
    return (1 + (1 / 2) + (1 / 3) + (1 / 4) + (1 / 5) + (1 / 6) + (1 / 7) + (1 / 8)) * (1 / (2 * PI));
}

// Function to calculate the harmonic series
double harmonicseries(int n)
{
    double sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += 1 / (i * (i + 1));
    }
    return sum;
}

// Function to calculate the value of z^n for a given n and z
double power(double z, int n)
{
    double result = 1;
    for (int i = 1; i <= n; i++) {
        result *= z;
    }
    return result;
}

int main()
{
    // Calculate the value of Euler-Mascheroni constant
    printf("Euler-Mascheroni constant: %f\n", eulermascheroni());

    // Calculate the value of harmonic series
    int n = 10;
    printf("Harmonic series of order %d: %f\n", n, harmonicseries(n));

    // Calculate the value of z^n for different values of n and z
    double z = 2;
    printf("2^10: %f\n", power(z, 10));
    printf("2^5: %f\n", power(z, 5));
    printf("2^2: %f\n", power(z, 2));

    // Calculate the value of SQRT2 using the formula
    printf("SQRT2: %f\n", SQRT2);

    return 0;
}