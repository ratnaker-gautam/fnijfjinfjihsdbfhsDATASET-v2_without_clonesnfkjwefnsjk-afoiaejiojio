//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Custom data types
typedef enum {
    CELSIUS,
    FAHRENHEIT,
    KELVIN
} TemperatureUnit;

// Function prototypes
double convertTemperature(double temperature, TemperatureUnit fromUnit, TemperatureUnit toUnit);
void printTemperatureConversion(double temperature, TemperatureUnit fromUnit, TemperatureUnit toUnit);

// Main function
int main() {
    // Celsius to Fahrenheit
    double celsius = 20.0;
    printTemperatureConversion(celsius, CELSIUS, FAHRENHEIT);

    // Fahrenheit to Celsius
    double fahrenheit = 68.0;
    printTemperatureConversion(fahrenheit, FAHRENHEIT, CELSIUS);

    // Kelvin to Fahrenheit
    double kelvin = 273.15;
    printTemperatureConversion(kelvin, KELVIN, FAHRENHEIT);

    // Fahrenheit to Kelvin
    fahrenheit = 32.0;
    printTemperatureConversion(fahrenheit, FAHRENHEIT, KELVIN);

    return 0;
}

// Function to convert temperature
double convertTemperature(double temperature, TemperatureUnit fromUnit, TemperatureUnit toUnit) {
    double convertedTemperature;

    // Convert from Celsius
    if (fromUnit == CELSIUS) {
        switch (toUnit) {
            case FAHRENHEIT:
                convertedTemperature = (temperature * 9.0 / 5.0) + 32.0;
                break;
            case KELVIN:
                convertedTemperature = temperature + 273.15;
                break;
            default:
                printf("Invalid conversion from Celsius to %d\n", toUnit);
                exit(EXIT_FAILURE);
        }
    } 
     // Convert from Fahrenheit
    else if (fromUnit == FAHRENHEIT) {
        switch (toUnit) {
            case CELSIUS:
                convertedTemperature = (temperature - 32.0) * 5.0 / 9.0;
                break;
            case KELVIN:
                convertedTemperature = (temperature + 459.67) * 5.0 / 9.0;
                break;
            default:
                printf("Invalid conversion from Fahrenheit to %d\n", toUnit);
                exit(EXIT_FAILURE);
        }
    } 
     // Convert from Kelvin
    else if (fromUnit == KELVIN) {
        switch (toUnit) {
            case CELSIUS:
                convertedTemperature = temperature - 273.15;
                break;
            case FAHRENHEIT:
                convertedTemperature = (temperature * 9.0 / 5.0) - 459.67;
                break;
            default:
                printf("Invalid conversion from Kelvin to %d\n", toUnit);
                exit(EXIT_FAILURE);
        }
    } 
    else {
        printf("Invalid temperature unit conversion: %d\n", fromUnit);
        exit(EXIT_FAILURE);
    }

    return convertedTemperature;
}

// Function to print temperature conversion
void printTemperatureConversion(double temperature, TemperatureUnit fromUnit, TemperatureUnit toUnit) {
    char *fromUnitString, *toUnitString;

    // Get unit strings
    switch (fromUnit) {
        case CELSIUS:
            fromUnitString = "Celsius";
            break;
        case FAHRENHEIT:
            fromUnitString = "Fahrenheit";
            break;
        case KELVIN:
            fromUnitString = "Kelvin";
            break;
        default:
            printf("Invalid temperature unit: %d\n", fromUnit);
            exit(EXIT_FAILURE);
    }

    switch (toUnit) {
        case CELSIUS:
            toUnitString = "Celsius";
            break;
        case FAHRENHEIT:
            toUnitString = "Fahrenheit";
            break;
        case KELVIN:
            toUnitString = "Kelvin";
            break;
        default:
            printf("Invalid temperature unit: %d\n", toUnit);
            exit(EXIT_FAILURE);
    }

    // Print conversion
    printf("%.2f %s is %.2f %s\n", temperature, fromUnitString, convertTemperature(temperature, fromUnit, toUnit), toUnitString);
}