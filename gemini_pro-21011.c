//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <float.h>

#define RAD_TO_DEG (180.0 / M_PI)
#define DEG_TO_RAD (M_PI / 180.0)

void print_complex(const char *label, double complex z) {
    printf("%s: (%g, %g)\n", label, creal(z), cimag(z));
}

int main() {
    double complex z1 = 1.0 + 2.0*I;
    double complex z2 = 3.0 - 4.0*I;

    print_complex("z1", z1);
    print_complex("z2", z2);

    printf("z1 + z2 = ");
    print_complex("", z1 + z2);

    printf("z1 - z2 = ");
    print_complex("", z1 - z2);

    printf("z1 * z2 = ");
    print_complex("", z1 * z2);

    printf("z1 / z2 = ");
    print_complex("", z1 / z2);

    printf("abs(z1) = %g\n", cabs(z1));
    printf("arg(z1) = %g degrees\n", carg(z1) * RAD_TO_DEG);

    printf("exp(z1) = ");
    print_complex("", cexp(z1));

    printf("log(z1) = ");
    print_complex("", clog(z1));

    printf("sin(z1) = ");
    print_complex("", csin(z1));

    printf("cos(z1) = ");
    print_complex("", ccos(z1));

    printf("tan(z1) = ");
    print_complex("", ctan(z1));

    printf("asin(z1) = ");
    print_complex("", casin(z1));

    printf("acos(z1) = ");
    print_complex("", cacos(z1));

    printf("atan(z1) = ");
    print_complex("", catan(z1));

    printf("sinh(z1) = ");
    print_complex("", csinh(z1));

    printf("cosh(z1) = ");
    print_complex("", cosh(z1));

    printf("tanh(z1) = ");
    print_complex("", tanh(z1));

    printf("asinh(z1) = ");
    print_complex("", casinh(z1));

    printf("acosh(z1) = ");
    print_complex("", cacosh(z1));

    printf("atanh(z1) = ");
    print_complex("", catanh(z1));

    return 0;
}