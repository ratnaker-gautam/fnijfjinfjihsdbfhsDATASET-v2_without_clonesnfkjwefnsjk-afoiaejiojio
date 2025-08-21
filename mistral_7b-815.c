//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: peaceful
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double real;
    double imag;
} complex;

complex add_complex(complex num1, complex num2) {
    complex result;

    result.real = num1.real + num2.real;
    result.imag = num1.imag + num2.imag;

    return result;
}

complex sub_complex(complex num1, complex num2) {
    complex result;

    result.real = num1.real - num2.real;
    result.imag = num1.imag - num2.imag;

    return result;
}

complex mul_complex(complex num1, complex num2) {
    complex result;

    result.real = (num1.real * num2.real) - (num1.imag * num2.imag);
    result.imag = (num1.real * num2.imag) + (num1.imag * num2.real);

    return result;
}

complex pow_complex(complex base, int exponent) {
    complex result;
    double angle;

    result.real = cos(PI * exponent / 2.0) * pow(base.real, exponent);
    result.imag = sin(PI * exponent / 2.0) * pow(base.real, exponent);

    angle = atan2(result.imag, result.real);
    result.imag = -sin(angle) * pow(base.real, exponent) + result.imag * cos(angle);
    result.real = cos(angle) * pow(base.real, exponent) + result.real * sin(angle);

    return result;
}

void print_complex(complex num) {
    if (num.imag >= 0)
        printf("%.2f + %.2fi", num.real, num.imag);
    else
        printf("%.2f %.2fi", num.real, num.imag);
}

int main() {
    complex num1, num2, sum, diff, prod, power;

    num1.real = 2.0;
    num1.imag = 3.0;

    num2.real = 1.0;
    num2.imag = 2.0;

    sum = add_complex(num1, num2);
    diff = sub_complex(num1, num2);
    prod = mul_complex(num1, num2);
    power = pow_complex(num1, 3);

    printf("Sum: ");
    print_complex(sum);
    printf("\n");

    printf("Difference: ");
    print_complex(diff);
    printf("\n");

    printf("Product: ");
    print_complex(prod);
    printf("\n");

    printf("Power: ");
    print_complex(power);
    printf("\n");

    return 0;
}