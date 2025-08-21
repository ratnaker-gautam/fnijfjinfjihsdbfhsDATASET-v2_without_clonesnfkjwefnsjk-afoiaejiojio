//Gemma-7B DATASET v1.0 Category: Temperature Converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_CONVERSIONS 10

typedef struct Conversion {
    float fahrenheit;
    float celsius;
    int index;
} Conversion;

Conversion conversions[MAX_CONVERSIONS];

void initializeConversions() {
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        conversions[i].fahrenheit = -1;
        conversions[i].celsius = -1;
        conversions[i].index = -1;
    }
}

void addConversion(float f, float c) {
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        if (conversions[i].fahrenheit == -1) {
            conversions[i].fahrenheit = f;
            conversions[i].celsius = c;
            conversions[i].index = i;
            return;
        }
    }

    printf("Error: No more conversions available.\n");
}

float convertFahrenheitToCelsius(float f) {
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        if (conversions[i].fahrenheit == f) {
            return conversions[i].celsius;
        }
    }

    return -1;
}

float convertCelsiusToFahrenheit(float c) {
    for (int i = 0; i < MAX_CONVERSIONS; i++) {
        if (conversions[i].celsius == c) {
            return conversions[i].fahrenheit;
        }
    }

    return -1;
}

int main() {
    initializeConversions();

    addConversion(60, 15);
    addConversion(32, 0);
    addConversion(100, 38);

    printf("Fahrenheit to Celsius:\n");
    printf("%f Fahrenheit is equal to %f Celsius.\n", 60, convertFahrenheitToCelsius(60));

    printf("Celsius to Fahrenheit:\n");
    printf("%f Celsius is equal to %f Fahrenheit.\n", 15, convertCelsiusToFahrenheit(15));

    return 0;
}