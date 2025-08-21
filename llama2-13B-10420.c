//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to convert units of length
void length_convert(float length, char from_unit, char to_unit) {
    if (from_unit == 'm' && to_unit == 'in') {
        length *= 0.083333;
    } else if (from_unit == 'm' && to_unit == 'ft') {
        length *= 0.3048;
    } else if (from_unit == 'in' && to_unit == 'ft') {
        length *= 12;
    } else if (from_unit == 'in' && to_unit == 'm') {
        length *= 0.0254;
    } else if (from_unit == 'ft' && to_unit == 'm') {
        length *= 0.3048;
    } else if (from_unit == 'ft' && to_unit == 'in') {
        length *= 12;
    } else {
        printf("Invalid unit conversion request.\n");
        return;
    }
    printf("Length in %c unit is %f\n", to_unit, length);
}

// Function to convert units of weight
void weight_convert(float weight, char from_unit, char to_unit) {
    if (from_unit == 'lb' && to_unit == 'kg') {
        weight *= 0.453592;
    } else if (from_unit == 'kg' && to_unit == 'lb') {
        weight *= 2.20462;
    } else {
        printf("Invalid unit conversion request.\n");
        return;
    }
    printf("Weight in %c unit is %f\n", to_unit, weight);
}

// Function to convert units of temperature
void temperature_convert(float temperature, char from_unit, char to_unit) {
    if (from_unit == '°C' && to_unit == '°F') {
        temperature *= 9/5 + 32;
    } else if (from_unit == '°F' && to_unit == '°C') {
        temperature *= 5/9 - 32;
    } else {
        printf("Invalid unit conversion request.\n");
        return;
    }
    printf("Temperature in %c unit is %f\n", to_unit, temperature);
}

int main() {
    float length, weight, temperature;
    char from_unit, to_unit;

    printf("Enter length in meters: ");
    scanf("%f", &length);
    printf("Enter unit of length (m/in/ft): ");
    scanf(" %c", &from_unit);
    printf("Enter unit of length to convert to (m/in/ft): ");
    scanf(" %c", &to_unit);

    length_convert(length, from_unit, to_unit);

    printf("Enter weight in pounds: ");
    scanf("%f", &weight);
    printf("Enter unit of weight (lb/kg): ");
    scanf(" %c", &from_unit);
    printf("Enter unit of weight to convert to (lb/kg): ");
    scanf(" %c", &to_unit);

    weight_convert(weight, from_unit, to_unit);

    printf("Enter temperature in Celsius: ");
    scanf("%f", &temperature);
    printf("Enter unit of temperature (°C/°F): ");
    scanf(" %c", &from_unit);
    printf("Enter unit of temperature to convert to (°C/°F): ");
    scanf(" %c", &to_unit);

    temperature_convert(temperature, from_unit, to_unit);

    return 0;
}