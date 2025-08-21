//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define surreal numbers
typedef struct {
    double real;
    double imag;
} surreal;

// Define a function to add surreal numbers
surreal add(surreal a, surreal b) {
    surreal result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Define a function to multiply surreal numbers
surreal multiply(surreal a, surreal b) {
    surreal result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

// Define a function to print surreal numbers
void print_surreal(surreal a) {
    printf("%.2f + %.2fi\n", a.real, a.imag);
}

int main() {
    surreal a, b, c;

    // Initialize surreal numbers
    a.real = 3.14;
    a.imag = 2.71;
    b.real = 4.56;
    b.imag = 7.89;

    // Add surreal numbers
    c = add(a, b);
    print_surreal(c);

    // Multiply surreal numbers
    c = multiply(a, b);
    print_surreal(c);

    return 0;
}