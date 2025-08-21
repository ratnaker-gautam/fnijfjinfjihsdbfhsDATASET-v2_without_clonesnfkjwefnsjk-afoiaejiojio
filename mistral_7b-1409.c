//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: detailed
#include <stdio.h>
#include <complex.h>

#define SIZE 5

typedef struct complex_number {
    double real;
    double imag;
} complex_t;

void print_complex(complex_t num) {
    printf("(%.2f, %.2fi)", num.real, num.imag);
}

complex_t add_complex(complex_t num1, complex_t num2) {
    complex_t sum;
    sum.real = num1.real + num2.real;
    sum.imag = num1.imag + num2.imag;
    return sum;
}

complex_t sub_complex(complex_t num1, complex_t num2) {
    complex_t diff;
    diff.real = num1.real - num2.real;
    diff.imag = num1.imag - num2.imag;
    return diff;
}

complex_t mul_complex(complex_t num1, complex_t num2) {
    complex_t product;
    product.real = num1.real * num2.real - num1.imag * num2.imag;
    product.imag = num1.real * num2.imag + num1.imag * num2.real;
    return product;
}

complex_t div_complex(complex_t num1, complex_t num2) {
    complex_t quotient;
    double denominator = sqrt(pow(num2.real, 2) + pow(num2.imag, 2));
    quotient.real = (num1.real * num2.real + num1.imag * num2.imag) / denominator;
    quotient.imag = (num1.imag * num2.real - num1.real * num2.imag) / denominator;
    return quotient;
}

int main() {
    complex_t num1, num2, sum, diff, product, quotient;

    printf("Enter complex number 1 (real and imaginary parts): ");
    scanf("%lf %lf", &num1.real, &num1.imag);

    printf("Enter complex number 2 (real and imaginary parts): ");
    scanf("%lf %lf", &num2.real, &num2.imag);

    sum = add_complex(num1, num2);
    printf("Sum: ");
    print_complex(sum);
    printf("\n");

    diff = sub_complex(num1, num2);
    printf("Difference: ");
    print_complex(diff);
    printf("\n");

    product = mul_complex(num1, num2);
    printf("Product: ");
    print_complex(product);
    printf("\n");

    quotient = div_complex(num1, num2);
    printf("Quotient: ");
    print_complex(quotient);
    printf("\n");

    return 0;
}