//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: mind-bending
#include <stdbool.h>
#include <complex.h>
#include <math.h>

// Mind-bending constants
#define TWIDDLE_FACTOR M_PI * 2.0 / 16
#define MAGIC_NUMBER 1 + sqrt(5)
#define GOLDEN_RATIO 1.618033988749894848204586834365638117720309179805762862135448622705260462818902449707200841851861706
#define TURING_CONSTANT 1.414213562373095048801688724209698078569671875376948073176679737990732478462107038850387534327641572

bool is_prime(int n)
{
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    int i = 5;
    while (i * i <= n)
    {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
        i += 6;
    }

    return true;
}

complex double twiddle_factor(int n)
{
    return cexp(-I * n * TWIDDLE_FACTOR);
}

double golden_ratio_power(int n)
{
    return pow(GOLDEN_RATIO, n);
}

double turing_constant_power(int n)
{
    return pow(TURING_CONSTANT, n);
}

int main()
{
    // Mind-bending variables
    int n = 100;
    complex double x[n];
    double y[n];

    // Mind-bending computations
    for (int i = 0; i < n; i++)
    {
        x[i] = twiddle_factor(i);
        y[i] = golden_ratio_power(i) * turing_constant_power(i);

        if (is_prime(i))
        {
            x[i] *= MAGIC_NUMBER;
            y[i] /= GOLDEN_RATIO;
        }
    }

    // Mind-bending output
    for (int i = 0; i < n; i++)
    {
        printf("x[%d] = %.16g + %.16gi\n", i, creal(x[i]), cimag(x[i]));
        printf("y[%d] = %.16g\n", i, y[i]);
    }

    return 0;
}