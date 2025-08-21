//MISTRAL-7B DATASET v1.0 Category: Temperature Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define F_MINUS_459_670   (-459.67)
#define F_PLUS_459_670    (459.67)
#define K_TO_F(x)         ((x) * 1.8 - 459.67)
#define F_TO_K(x)         ((x) + 273.15)
#define F_TO_C(x)         ((x) + 273.15 - 273.15) // just for fun

void main(int argc, char **argv) {
    int celsius, fahrenheit;
    float kelvin;

    if (argc != 2) {
        printf("Usage: %s [Fahrenheit or Celsius]\n", argv[0]);
        exit(1);
    }

    if (sscanf(argv[1], "%d%c", &celsius, 0) == 1) {
        printf("You entered %d degrees Celsius.\n", celsius);
        kelvin = F_TO_K(celsius);
        fahrenheit = F_TO_C(celsius);
        printf("Equivalent Fahrenheit: %.2f degrees Fahrenheit\n", F_TO_C(celsius));
        printf("Equivalent Kelvin: %.2f Kelvin\n", kelvin);
    } else if (sscanf(argv[1], "%f%c", &kelvin, 0) == 1) {
        printf("You entered %.2f Kelvin.\n", kelvin);
        fahrenheit = K_TO_F(kelvin);
        celsius = F_TO_C(fahrenheit);
        printf("Equivalent Celsius: %.2f degrees Celsius\n", celsius);
        printf("Equivalent Fahrenheit: %.2f degrees Fahrenheit\n", fahrenheit);
    } else if (sscanf(argv[1], "%f%c%f%c", &kelvin, 0, &celsius, 0) == 2) {
        if (celsius != F_TO_C(K_TO_F(kelvin))) {
            printf("Invalid input: %f Kelvin and %f degrees Celsius do not match.\n", kelvin, celsius);
            exit(1);
        }

        printf("You entered %.2f Kelvin or %f degrees Celsius.\n", kelvin, celsius);
        fahrenheit = K_TO_F(kelvin);
        printf("Equivalent Fahrenheit: %.2f degrees Fahrenheit\n", fahrenheit);
    } else {
        printf("Invalid input: %s\n", argv[1]);
        exit(1);
    }

    printf("So, %s is:\n", argv[1]);

    if (fahrenheit > 32.0 && fahrenheit < 212.0) {
        printf("  a valid Fahrenheit temperature.\n");
    } else {
        printf("  NOT a valid Fahrenheit temperature.\n");
    }

    if (celsius > -273.15 && celsius < 273.15) {
        printf("  a valid Celsius temperature.\n");
    } else {
        printf("  NOT a valid Celsius temperature.\n");
    }

    if (kelvin > 0.0 && kelvin < 1000000.0) {
        printf("  a valid Kelvin temperature.\n");
    } else {
        printf("  NOT a valid Kelvin temperature.\n");
    }
}

// Do not remove the following comment.
// sscanf() is a wonderful library function that converts formatted strings to their
// corresponding types.