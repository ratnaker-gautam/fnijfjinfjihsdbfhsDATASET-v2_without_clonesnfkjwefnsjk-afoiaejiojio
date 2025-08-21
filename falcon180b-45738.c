//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double real;
    double imag;
} Complex;

Complex add_complex(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

Complex multiply_complex(Complex a, Complex b) {
    Complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

Complex conjugate_complex(Complex a) {
    Complex result;
    result.real = a.real;
    result.imag = -a.imag;
    return result;
}

Complex magnitude_complex(Complex a) {
    Complex result;
    double mag = sqrt(a.real * a.real + a.imag * a.imag);
    result.real = mag;
    result.imag = 0;
    return result;
}

Complex phase_angle_complex(Complex a) {
    Complex result;
    double angle = atan2(a.imag, a.real);
    result.real = angle / PI * 180;
    result.imag = 0;
    return result;
}

void print_complex(Complex a) {
    printf("%.2f + %.2fi\n", a.real, a.imag);
}

int main() {
    Complex a, b, c, d;

    printf("Enter the real and imaginary parts of complex number a: ");
    scanf("%lf %lf", &a.real, &a.imag);

    printf("Enter the real and imaginary parts of complex number b: ");
    scanf("%lf %lf", &b.real, &b.imag);

    a = add_complex(a, b);
    printf("Sum of a and b: ");
    print_complex(a);

    b = multiply_complex(a, b);
    printf("Product of a and b: ");
    print_complex(b);

    c = conjugate_complex(a);
    printf("Conjugate of a: ");
    print_complex(c);

    d = magnitude_complex(a);
    printf("Magnitude of a: ");
    print_complex(d);

    d = phase_angle_complex(a);
    printf("Phase angle of a: ");
    print_complex(d);

    return 0;
}