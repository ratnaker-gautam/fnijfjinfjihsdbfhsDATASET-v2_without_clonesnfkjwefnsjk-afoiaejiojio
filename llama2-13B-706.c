//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>

#define MAX_LENGTH 1024
#define MAX_NUMBER 100000

// Structure to store a complex number
typedef struct {
    double real;
    double imag;
} complex;

// Function to create a complex number from a real and imaginary part
complex create_complex(double real, double imag) {
    complex c;
    c.real = real;
    c.imag = imag;
    return c;
}

// Function to add two complex numbers
complex add_complexes(complex a, complex b) {
    complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

// Function to multiply two complex numbers
complex multiply_complexes(complex a, complex b) {
    complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

// Function to calculate the magnitude and angle of a complex number
void magnitude_and_angle(complex c) {
    double magnitude = sqrt(c.real * c.real + c.imag * c.imag);
    double angle = atan2(c.imag, c.real);
    printf("Magnitude: %f\nAngle: %f degrees\n", magnitude, angle * 180 / M_PI);
}

// Function to calculate the Euler's identity for a given complex number
void euler_identity(complex c) {
    complex z = create_complex(cos(c.real), sin(c.real));
    complex w = create_complex(0, 1);
    complex euler = multiply_complexes(z, w);
    magnitude_and_angle(euler);
}

int main() {
    srand(time(NULL));
    complex a = create_complex(drand48(), drand48());
    complex b = create_complex(drand48(), drand48());
    complex c = add_complexes(a, b);
    complex d = multiply_complexes(a, b);
    magnitude_and_angle(c);
    magnitude_and_angle(d);
    euler_identity(a);
    euler_identity(b);
    euler_identity(c);
    euler_identity(d);
    return 0;
}