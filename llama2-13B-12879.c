//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a struct to represent a complex number
typedef struct {
    double real;
    double imag;
} complex;

// Function to read a complex number from a file
complex read_complex(FILE *file) {
    double real, imag;
    fscanf(file, "%lf%lf", &real, &imag);
    return (complex) {real, imag};
}

// Function to write a complex number to a file
void write_complex(FILE *file, complex c) {
    fprintf(file, "%lf%lf", c.real, c.imag);
}

// Function to calculate the magnitude of a complex number
double magnitude(complex c) {
    return sqrt(pow(c.real, 2) + pow(c.imag, 2));
}

// Function to calculate the argument of a complex number
double argument(complex c) {
    return atan2(c.imag, c.real);
}

int main() {
    // Open a file for reading and writing
    FILE *file = fopen("complex_numbers.txt", "r+");

    // Read a complex number from the file
    complex c1 = read_complex(file);

    // Calculate the magnitude and argument of c1
    double mag1 = magnitude(c1);
    double arg1 = argument(c1);

    // Print the results
    printf("Magnitude of c1: %lf\n", mag1);
    printf("Argument of c1: %lf\n", arg1);

    // Write the results to the file
    write_complex(file, c1);

    // Read another complex number from the file
    complex c2 = read_complex(file);

    // Calculate the magnitude and argument of c2
    double mag2 = magnitude(c2);
    double arg2 = argument(c2);

    // Print the results
    printf("Magnitude of c2: %lf\n", mag2);
    printf("Argument of c2: %lf\n", arg2);

    // Write the results to the file
    write_complex(file, c2);

    // Close the file
    fclose(file);

    return 0;
}